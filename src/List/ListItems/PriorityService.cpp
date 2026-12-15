#include "PriorityService.h"
#include <algorithm>
#include <map>

PriorityService::PriorityService()
{
    make();
}

void
PriorityService::make()
{
    // Note: Everything is string because we suppose that we are getting the data from storage
    // ID, position, name, icon, color, icon when the item has a description (hollow)
    priorities = { PriorityEntity::setFromVector({ std::to_string(OPTIONAL), "0", "optional", "✦", "LIGHT_GRAY", "✧" }),
                   PriorityEntity::setFromVector({ std::to_string(MINOR), "1", "minor", "▸", "BLUE", "▹" }),
                   PriorityEntity::setFromVector({ std::to_string(NORMAL), "2", "normal", "◆", "GREEN", "◇" }),
                   PriorityEntity::setFromVector({ std::to_string(MAJOR), "3", "major", "▲", "YELLOW", "△" }),
                   PriorityEntity::setFromVector({ std::to_string(CRITICAL), "4", "critical", "▣", "WHITE", "▢" }) };
}

PriorityEntity
PriorityService::find(int priorityId)
{
    for (const PriorityEntity& priorityEntity : priorities) {
        if (*priorityEntity.getId() == priorityId) {
            return priorityEntity;
        }
    }

    throw std::invalid_argument("Priority ID: " + std::to_string(priorityId) + " is not valid.");
}

std::string
PriorityService::canonicalName(const std::string& name)
{
    // Backward compatibility: priorities were renamed, same order and ids
    static const std::map<std::string, std::string> legacyAliases = {
        { "low", "optional" },
        { "medium", "minor" },
        { "high", "normal" },
        { "urgent", "major" },
    };

    auto it = legacyAliases.find(name);
    return it != legacyAliases.end() ? it->second : name;
}

PriorityEntity
PriorityService::getPriorityFromName(const std::string& name)
{
    const std::string currentName = canonicalName(name);
    for (const PriorityEntity& priority : priorities) {
        if (*priority.getName() == currentName) {
            return priority;
        }
    }

    return PriorityEntity::setFromVector({ std::to_string(-1), "-1", "invalid", "◌", "WHITE" });
}

std::vector<std::string>
PriorityService::getPrioritiesNames()
{
    std::vector<std::string> priorityNames;
    priorityNames.reserve(priorities.size());
    for (const PriorityEntity& priority : priorities) {
        priorityNames.push_back(*priority.getName());
    }

    return priorityNames;
}

std::string
PriorityService::getNamesAsString()
{
    std::string prioritiesStr;
    for (const PriorityEntity& priority : priorities) {
        prioritiesStr += *priority.getName() + " ";
    }

    prioritiesStr.pop_back(); // remove last space

    return prioritiesStr;
}

bool
PriorityService::isIdValid(int priorityId)
{
    return std::any_of(priorities.begin(), priorities.end(), [priorityId](const PriorityEntity& priorityEntity) {
        return *priorityEntity.getId() == priorityId;
    });
}

bool
PriorityService::isNameValid(const std::string& priorityName)
{
    const std::string currentName = canonicalName(priorityName);
    return std::any_of(priorities.begin(), priorities.end(), [&currentName](const PriorityEntity& priorityEntity) {
        return *priorityEntity.getName() == currentName;
    });
}

int
PriorityService::getIdFromName(const std::string& priority)
{
    const std::string currentName = canonicalName(priority);
    for (const PriorityEntity& priorityEntity : priorities) {
        if (*priorityEntity.getName() == currentName) {
            return *priorityEntity.getId();
        }
    }

    throw std::invalid_argument("Priority: " + priority + " is not valid.");
}

std::string
PriorityService::getNameFromId(int priorityId)
{
    for (const PriorityEntity& priorityEntity : priorities) {
        if (*priorityEntity.getId() == priorityId) {
            return *priorityEntity.getName();
        }
    }

    throw std::invalid_argument("Priority ID: " + std::to_string(priorityId) + " is not valid.");
}

bool
PriorityService::isMax(const std::string& priorityName)
{
    int priorityInt = getIdFromName(priorityName);
    priorityInt++;
    if (isIdValid(priorityInt)) {
        return false;
    }
    return true;
}

bool
PriorityService::isMin(const std::string& priorityName)
{
    int priorityInt = getIdFromName(priorityName);
    priorityInt--;
    if (isIdValid(priorityInt)) {
        return false;
    }
    return true;
}
