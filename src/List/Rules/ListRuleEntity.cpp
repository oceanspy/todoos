#include "ListRuleEntity.h"
#include <stdexcept>
#include <utility>

const std::string ListRuleEntity::TYPE_DIR = "dir";
const std::string ListRuleEntity::STATUS_ACTIVE = "active";
const std::string ListRuleEntity::STATUS_PAUSED = "paused";
const std::string ListRuleEntity::DEFAULT_VARIANT = "default";
const int ListRuleEntity::DEFAULT_PRIORITY = 100;

ListRuleEntity::ListRuleEntity(std::string id, std::string type, std::string rule, std::string list)
  : id(std::move(id))
  , type(std::move(type))
  , rule(std::move(rule))
  , list(std::move(list))
{
}

std::string
ListRuleEntity::getId() const
{
    return id;
}

std::string
ListRuleEntity::getType() const
{
    return type;
}

std::string
ListRuleEntity::getRule() const
{
    return rule;
}

std::string
ListRuleEntity::getList() const
{
    return list;
}

std::string
ListRuleEntity::getVariant() const
{
    return variant;
}

int
ListRuleEntity::getPriority() const
{
    return priority;
}

std::string
ListRuleEntity::getStatus() const
{
    return status;
}

bool
ListRuleEntity::isActive() const
{
    return status == STATUS_ACTIVE;
}

std::string
ListRuleEntity::describe() const
{
    return type + ": " + rule;
}

std::string
ListRuleEntity::describeAsSource() const
{
    return "rule \xC2\xB7 " + describe();
}

void
ListRuleEntity::setId(std::string id)
{
    this->id = std::move(id);
}

void
ListRuleEntity::setType(std::string type)
{
    this->type = std::move(type);
}

void
ListRuleEntity::setRule(std::string rule)
{
    this->rule = std::move(rule);
}

void
ListRuleEntity::setList(std::string list)
{
    this->list = std::move(list);
}

void
ListRuleEntity::setVariant(std::string variant)
{
    this->variant = std::move(variant);
}

void
ListRuleEntity::setPriority(int priority)
{
    this->priority = priority;
}

void
ListRuleEntity::setStatus(std::string status)
{
    if (status != STATUS_ACTIVE && status != STATUS_PAUSED) {
        throw std::invalid_argument("Rule status must be \"" + STATUS_ACTIVE + "\" or \"" + STATUS_PAUSED + "\".");
    }
    this->status = std::move(status);
}

ListRuleEntity
ListRuleEntity::setFromVector(const std::vector<std::string>& row)
{
    if (row.size() < 4) {
        throw std::invalid_argument("A rule needs at least: id,type,rule,list");
    }

    ListRuleEntity entity(row[0], row[1], row[2], row[3]);
    if (row.size() > 4 && !row[4].empty()) {
        entity.setVariant(row[4]);
    }
    if (row.size() > 5 && !row[5].empty()) {
        try {
            entity.setPriority(std::stoi(row[5]));
        } catch (const std::exception&) {
            entity.setPriority(DEFAULT_PRIORITY);
        }
    }
    if (row.size() > 6 && !row[6].empty()) {
        try {
            entity.setStatus(row[6]);
        } catch (const std::invalid_argument&) {
            entity.setStatus(STATUS_ACTIVE);
        }
    }

    return entity;
}

std::vector<std::string>
ListRuleEntity::makeVector(const ListRuleEntity& rule)
{
    return { rule.id, rule.type, rule.rule, rule.list, rule.variant, std::to_string(rule.priority), rule.status };
}
