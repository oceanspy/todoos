#include "StatusService.h"

StatusService::StatusService()
{
    make();
}

void
StatusService::make()
{
    // NOTE: Everything is string because we suppose that we are getting the data from storage
    // ID, position, name, commandName, icon, color, style, statusIsClosed, statusIsCancelled, statusIsPassive
    statuses = {
        StatusEntity::setFromVector(
            { std::to_string(QUEUED), "0", "queued", "queued", "📥", "WHITE", "", "false", "false", "false" }),
        StatusEntity::setFromVector({ std::to_string(STARTED),
                                      "1",
                                      "started",
                                      "started",
                                      "🔨",
                                      "LIGHT_YELLOW",
                                      "ITALIC",
                                      "false",
                                      "false",
                                      "false" }),
        StatusEntity::setFromVector({ std::to_string(TRIAGED),
                                      "2",
                                      "triaged",
                                      "triaged",
                                      "⚖️",
                                      "LIGHT_CYAN",
                                      "ITALIC",
                                      "false",
                                      "false",
                                      "true" }),
        StatusEntity::setFromVector(
            { std::to_string(PAUSED), "3", "paused", "paused", "⏸️", "LIGHT_BLUE", "ITALIC", "false", "false", "true" }),
        StatusEntity::setFromVector({ std::to_string(BLOCKED),
                                      "4",
                                      "blocked",
                                      "blocked",
                                      "🧱",
                                      "MAGENTA",
                                      "ITALIC",
                                      "false",
                                      "false",
                                      "true" }),
        StatusEntity::setFromVector({ std::to_string(COMPLETED),
                                      "6",
                                      "completed",
                                      "completed",
                                      "✅",
                                      "GRAY",
                                      "ITALIC",
                                      "true",
                                      "false",
                                      "true" }),
        StatusEntity::setFromVector({ std::to_string(CANCELLED),
                                      "7",
                                      "cancelled",
                                      "cancelled",
                                      "🚫",
                                      "GRAY",
                                      "STRIKETHROUGH",
                                      "true",
                                      "true",
                                      "true" })
    };
}

StatusEntity
StatusService::find(int statusId)
{
    for (const StatusEntity& statusEntity : statuses) {
        if (*statusEntity.getId() == statusId) {
            return statusEntity;
        }
    }

    throw std::invalid_argument("Status ID: " + std::to_string(statusId) + " is not valid.");
}

StatusEntity
StatusService::getStatusFromName(const std::string& name)
{
    for (const StatusEntity& statusEntity : statuses) {
        if (*statusEntity.getCommandName() == name) {
            return statusEntity;
        }
    }

    // Backward compatibility: map old commandNames to current ones
    static const std::map<std::string, std::string> legacyAliases = {
        { "to-do", "queued" },
        { "reviewing", "triaged" },
    };

    auto it = legacyAliases.find(name);
    if (it != legacyAliases.end()) {
        return getStatusFromName(it->second);
    }

    return StatusEntity::setFromVector(
        { std::to_string(-1), "-1", "invalid", "invalid", "❓", "2", "WHITE", "", "false", "false", "false" });
}

std::vector<std::string>
StatusService::getStatusesNames()
{
    std::vector<std::string> statusNames;
    statusNames.reserve(statuses.size());
    for (const StatusEntity& status : statuses) {
        statusNames.push_back(*status.getName());
    }

    return statusNames;
}

std::string
StatusService::getCommandNamesAsString()
{
    std::string statusesStr;
    for (const StatusEntity& status : statuses) {
        statusesStr += *status.getCommandName() + " ";
    }

    statusesStr.pop_back(); // remove last space

    return statusesStr;
}

bool
StatusService::isIdValid(int statusId)
{
    return std::ranges::any_of(statuses.begin(), statuses.end(), [statusId](const StatusEntity& statusEntity) {
        return *statusEntity.getId() == statusId;
    });
}

bool
StatusService::isNameValid(const std::string& statusName)
{
    return std::ranges::any_of(statuses.begin(), statuses.end(), [statusName](const StatusEntity& statusEntity) {
        return *statusEntity.getCommandName() == statusName;
    });
}

int
StatusService::getIdFromName(const std::string& statusName)
{
    for (const StatusEntity& statusEntity : statuses) {
        if (*statusEntity.getCommandName() == statusName) {
            return *statusEntity.getId();
        }
    }

    throw std::invalid_argument("Status: " + statusName + " is not valid.");
}

std::string
StatusService::getNameFromId(int statusId)
{
    for (const StatusEntity& statusEntity : statuses) {
        if (*statusEntity.getId() == statusId) {
            return *statusEntity.getName();
        }
    }

    throw std::invalid_argument("Status ID: " + std::to_string(statusId) + " is not valid.");
}

bool
StatusService::isClosed(std::string statusName)
{
    for (const StatusEntity& statusEntity : statuses) {
        if (*statusEntity.getName() == statusName) {
            return *statusEntity.isClosed();
        }
    }

    throw std::invalid_argument("Status: " + statusName + " is not valid.");
}
