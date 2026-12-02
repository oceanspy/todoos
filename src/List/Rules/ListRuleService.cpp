#include "ListRuleService.h"
#include "../ListItemId.h"
#include "../ListName.h"
#include <algorithm>
#include <stdexcept>

ListRuleService::ListRuleService(IOService& ioService,
                                 ListRuleRepository& listRuleRepository,
                                 ListService& listService,
                                 ConfigService& configService)
  : ioService(ioService)
  , listRuleRepository(listRuleRepository)
  , listService(listService)
  , configService(configService)
{
    matchers[ListRuleEntity::TYPE_DIR] = &dirMatcher;
}

std::vector<ListRuleEntity>
ListRuleService::get()
{
    return listRuleRepository.get();
}

ListRuleEntity
ListRuleService::find(const std::string& id)
{
    for (const ListRuleEntity& rule : get()) {
        if (rule.getId() == id) {
            return rule;
        }
    }
    throw std::invalid_argument("Rule not found: " + id);
}

std::optional<ListRuleEntity>
ListRuleService::findByTypeAndRule(const std::string& type, const std::string& rule)
{
    for (const ListRuleEntity& existing : get()) {
        if (existing.getType() == type && existing.getRule() == rule) {
            return existing;
        }
    }
    return std::nullopt;
}

ListRuleEntity
ListRuleService::add(const std::string& type,
                     const std::string& value,
                     const std::string& list,
                     const ListRuleContext& context)
{
    if (!listService.isListExist(list)) {
        throw std::invalid_argument("List not found: " + list);
    }
    std::string rule = getMatcher(type).normalize(value, context);

    std::optional<ListRuleEntity> existing = findByTypeAndRule(type, rule);
    if (existing.has_value()) {
        existing->setList(list);
        existing->setVariant(ListRuleEntity::DEFAULT_VARIANT);
        existing->setStatus(ListRuleEntity::STATUS_ACTIVE);
        listRuleRepository.update(existing->getId(), existing.value());
        return existing.value();
    }

    ListRuleEntity entity(generateId(), type, rule, list);
    listRuleRepository.create(entity);
    return entity;
}

void
ListRuleService::remove(const std::string& id)
{
    if (!listRuleRepository.remove(id)) {
        throw std::invalid_argument("Rule not found: " + id);
    }
}

ListRuleEntity
ListRuleService::pause(const std::string& id)
{
    ListRuleEntity rule = find(id);
    rule.setStatus(ListRuleEntity::STATUS_PAUSED);
    listRuleRepository.update(id, rule);
    return rule;
}

ListRuleEntity
ListRuleService::resume(const std::string& id)
{
    ListRuleEntity rule = find(id);
    rule.setStatus(ListRuleEntity::STATUS_ACTIVE);
    listRuleRepository.update(id, rule);
    return rule;
}

std::optional<ListRuleEntity>
ListRuleService::findMatching(const ListRuleContext& context)
{
    std::optional<ListRuleEntity> best;
    int bestSpecificity = 0;

    for (const ListRuleEntity& rule : get()) {
        if (!rule.isActive() || !isApplicable(rule) || !matches(rule, context)) {
            continue;
        }

        int specificity = getMatcher(rule.getType()).specificity(rule, context);
        // strictly better only: on a tie, the first rule of the file wins
        if (!best.has_value() || rule.getPriority() > best->getPriority() ||
            (rule.getPriority() == best->getPriority() && specificity > bestSpecificity)) {
            best = rule;
            bestSpecificity = specificity;
        }
    }

    return best;
}

bool
ListRuleService::matches(const ListRuleEntity& rule, const ListRuleContext& context)
{
    if (!isTypeSupported(rule.getType())) {
        return false;
    }
    return getMatcher(rule.getType()).matches(rule, context);
}

std::string
ListRuleService::getProblem(const ListRuleEntity& rule)
{
    if (!isTypeSupported(rule.getType())) {
        return "unknown type";
    }
    if (!listService.isListExist(rule.getList())) {
        return "list not found";
    }
    std::string variant = rule.getVariant();
    if (!ListName::isVariantExists(variant)) {
        return "invalid variant";
    }
    return "";
}

bool
ListRuleService::isApplicable(const ListRuleEntity& rule)
{
    return getProblem(rule).empty();
}

bool
ListRuleService::isTypeSupported(const std::string& type)
{
    return matchers.contains(type);
}

ListRuleMatcherInterface&
ListRuleService::getMatcher(const std::string& type)
{
    auto matcher = matchers.find(type);
    if (matcher == matchers.end()) {
        throw std::invalid_argument("Unknown rule type: " + type + " (available: " + ListRuleEntity::TYPE_DIR + ")");
    }
    return *matcher->second;
}

std::string
ListRuleService::generateId()
{
    std::string generationType = configService.getValue("idRandomGenerationType");
    std::string id;
    do {
        id = ListItemId::generate(generationType);
    } while (std::ranges::any_of(get(), [&id](const ListRuleEntity& rule) { return rule.getId() == id; }));
    return id;
}

std::pair<std::string, std::string>
ListRuleService::parseWhen(const std::string& when)
{
    std::size_t separator = when.find(':');
    if (separator == std::string::npos || separator == 0) {
        throw std::invalid_argument("Please give the rule as {type}:{value}, e.g. dir:~/projects");
    }
    return { when.substr(0, separator), when.substr(separator + 1) };
}

int
ListRuleService::renameList(const std::string& oldListName, const std::string& newListName)
{
    std::vector<ListRuleEntity> rules = get();
    int changed = 0;
    for (ListRuleEntity& rule : rules) {
        if (rule.getList() == oldListName) {
            rule.setList(newListName);
            changed++;
        }
    }

    if (changed > 0) {
        listRuleRepository.save(rules);
    }
    return changed;
}

int
ListRuleService::removeList(const std::string& listName)
{
    std::vector<ListRuleEntity> rules = get();
    std::vector<ListRuleEntity> kept;
    for (const ListRuleEntity& rule : rules) {
        if (rule.getList() != listName) {
            kept.push_back(rule);
        }
    }

    int removed = static_cast<int>(rules.size() - kept.size());
    if (removed > 0) {
        listRuleRepository.save(kept);
    }
    return removed;
}

void
ListRuleService::subscribeToEvents(EventBus& eventBus)
{
    eventBus.subscribe("listRenamed", [this](Event event) {
        std::string payload = event.getPayload();
        std::size_t separator = payload.find(' ');
        if (separator != std::string::npos) {
            renameList(payload.substr(0, separator), payload.substr(separator + 1));
        }
    });
    eventBus.subscribe("listRemoved", [this](Event event) {
        int removed = removeList(event.getPayload());
        if (removed > 0) {
            ioService.info("Removed " + std::to_string(removed) + " rule" + (removed > 1 ? "s" : "") +
                           " pointing to list " + event.getPayload() + ".");
        }
    });
}
