#include "ListRuleRepository.h"
#include <utility>

ListRuleRepository::ListRuleRepository(DataSerializerInterface* fileDataService, std::filesystem::path filePath)
  : fileDataService(fileDataService)
  , filePath(std::move(filePath))
{
}

std::vector<ListRuleEntity>
ListRuleRepository::get()
{
    if (cacheLoaded) {
        return cacheItems;
    }

    cacheItems = {};
    if (std::filesystem::exists(filePath)) {
        fileDataService->load(filePath);
        for (const std::vector<std::string>& row : fileDataService->read(0)) {
            try {
                cacheItems.push_back(ListRuleEntity::setFromVector(row));
            } catch (const std::invalid_argument&) {
                // an unreadable line is skipped, the others still apply
            }
        }
    }
    cacheLoaded = true;

    return cacheItems;
}

void
ListRuleRepository::create(const ListRuleEntity& rule)
{
    fileDataService->load(filePath);
    fileDataService->append({ ListRuleEntity::makeVector(rule) });
    resetCache();
}

bool
ListRuleRepository::update(const std::string& id, const ListRuleEntity& rule)
{
    std::vector<ListRuleEntity> rules = get();
    bool found = false;
    for (ListRuleEntity& existing : rules) {
        if (existing.getId() == id) {
            existing = rule;
            found = true;
        }
    }

    if (found) {
        save(rules);
    }
    return found;
}

bool
ListRuleRepository::remove(const std::string& id)
{
    std::vector<ListRuleEntity> rules = get();
    std::vector<ListRuleEntity> kept;
    for (const ListRuleEntity& rule : rules) {
        if (rule.getId() != id) {
            kept.push_back(rule);
        }
    }

    if (kept.size() == rules.size()) {
        return false;
    }
    save(kept);
    return true;
}

void
ListRuleRepository::save(const std::vector<ListRuleEntity>& rules)
{
    std::vector<std::vector<std::string>> rows;
    rows.reserve(rules.size());
    for (const ListRuleEntity& rule : rules) {
        rows.push_back(ListRuleEntity::makeVector(rule));
    }

    fileDataService->load(filePath);
    fileDataService->write(rows);
    resetCache();
}

void
ListRuleRepository::resetCache()
{
    cacheItems = {};
    cacheLoaded = false;
}
