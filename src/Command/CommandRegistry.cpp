#include "CommandRegistry.h"
#include "CommandShortcut.h"
#include <algorithm>
#include <stdexcept>

CommandRegistry::CommandRegistry()
{
    make();
}

/*
 *
 * For a new command, add:
 * the command to the struct in CommandRegistry.h
 * the command id to the commandIds vector
 * and add the command to the commands map with its name
 * => Edit the controllers
 *
 */

void
CommandRegistry::make()
{
    commandIds = { SHOW,     ADD,      EDIT,    APPEND, PREPEND, FIND,     PRIORITY, INCREASE,  DECREASE, SET,
                   TYPE,     STATUS,   QUEUE,   START,  PAUSE,   TRIAGE,   BLOCKED,  COMPLETE,  CANCEL,   RESET,
                   REMOVE,   ARCHIVE,  RESTORE, MOVE,   COPY,    EMPTY,    CLEAN,    DUPLICATE, ATTACH,   DETACH,
                   REASSIGN, DEADLINE, LIST,    USE,    STATS,   DESCRIBE, COMMANDS };

    // loop to commandIds to get the command name
    for (int commandId : commandIds) {
        commands[commandId] = CommandEntity();
        commands[commandId].id = commandId;
    }

    for (const auto& [commandId, commandEntity] : commands) {
        switch (commandId) {
            case SHOW:
                commands[commandId].name = "show";
                break;
            case ADD:
                commands[commandId].name = "add";
                break;
            case EDIT:
                commands[commandId].name = "edit";
                break;
            case APPEND:
                commands[commandId].name = "append";
                break;
            case PREPEND:
                commands[commandId].name = "prepend";
                break;
            case FIND:
                commands[commandId].name = "find";
                break;
            case PRIORITY:
                commands[commandId].name = "priority";
                break;
            case INCREASE:
                commands[commandId].name = "increase";
                break;
            case DECREASE:
                commands[commandId].name = "decrease";
                break;
            case SET:
                commands[commandId].name = "set";
                break;
            case TYPE:
                commands[commandId].name = "type";
                break;
            case STATUS:
                commands[commandId].name = "status";
                break;
            case QUEUE:
                commands[commandId].name = "queue";
                break;
            case START:
                commands[commandId].name = "start";
                break;
            case PAUSE:
                commands[commandId].name = "pause";
                break;
            case TRIAGE:
                commands[commandId].name = "triage";
                break;
            case BLOCKED:
                commands[commandId].name = "block";
                break;
            case COMPLETE:
                commands[commandId].name = "complete";
                break;
            case CANCEL:
                commands[commandId].name = "cancel";
                break;
            case RESET:
                commands[commandId].name = "reset";
                break;
            case REMOVE:
                commands[commandId].name = "remove";
                break;
            case ARCHIVE:
                commands[commandId].name = "archive";
                break;
            case RESTORE:
                commands[commandId].name = "restore";
                break;
            case MOVE:
                commands[commandId].name = "move";
                break;
            case COPY:
                commands[commandId].name = "copy";
                break;
            case EMPTY:
                commands[commandId].name = "empty";
                break;
            case CLEAN:
                commands[commandId].name = "clean";
                break;
            case DUPLICATE:
                commands[commandId].name = "duplicate";
                break;
            case ATTACH:
                commands[commandId].name = "attach";
                break;
            case DETACH:
                commands[commandId].name = "detach";
                break;
            case REASSIGN:
                commands[commandId].name = "reassign";
                break;
            case DEADLINE:
                commands[commandId].name = "deadline";
                break;
            case LIST:
                commands[commandId].name = "list";
                break;
            case USE:
                commands[commandId].name = "use";
                break;
            case STATS:
                commands[commandId].name = "stats";
                break;
            case DESCRIBE:
                commands[commandId].name = "describe";
                break;
            case COMMANDS:
                commands[commandId].name = Command::COMMAND_AUTOCOMPLETE;
                commands[commandId].showInAutocomplete = false;
                break;
            default:
                break;
        }
    }
}

bool
CommandRegistry::isValid(const std::string& commandNameToEvaluate)
{
    return std::any_of(commands.begin(), commands.end(), [&commandNameToEvaluate](const auto& command) {
        return command.second.name == commandNameToEvaluate;
    });
}

bool
CommandRegistry::isBeginningOfCommand(const std::string& partialCommandNameToEvaluate)
{
    return std::any_of(commands.begin(), commands.end(), [&partialCommandNameToEvaluate](const auto& command) {
        return command.second.name.compare(0, partialCommandNameToEvaluate.size(), partialCommandNameToEvaluate) == 0;
    });
}

int
CommandRegistry::getCommandId(const std::string& commandName)
{
    auto it = std::find_if(
        commands.begin(), commands.end(), [&commandName](const auto& pair) { return pair.second.name == commandName; });

    if (it != commands.end()) {
        return it->second.id;
    }

    throw std::invalid_argument("Invalid command.");
}

std::vector<std::string>
CommandRegistry::getMainCommandNames(bool showOnlyAutocomplete)
{
    std::vector<std::string> commandNames;
    commandNames.reserve(commands.size());
    for (const auto& [commandId, commandEntity] : commands) {
        if (showOnlyAutocomplete && !commandEntity.showInAutocomplete) {
            continue;
        }
        commandNames.push_back(commandEntity.name);
    }

    return commandNames;
}

bool
CommandRegistry::isCommandValidWithOptions(Command& command)
{
    // autocompletion takes the options of the command being typed: it decides itself what to suggest
    if (command.getOptions().empty() || command.getName() == "show" ||
        command.getName() == Command::COMMAND_AUTOCOMPLETE) {
        return true;
    }

    const auto options = command.getOptions();
    return std::any_of(options.begin(), options.end(), [&command](const auto& option) {
        if (option.first == "list") {
            return true;
        } else if (option.first == "priority") {
            if (command.getName() == "show" || command.getName() == "add" || command.getName() == "edit" ||
                command.getName() == "append" || command.getName() == "prepend") {
                return true;
            }
        } else if (option.first == "status") {
            if (command.getName() == "show" || command.getName() == "add" || command.getName() == "edit" ||
                command.getName() == "append" || command.getName() == "prepend") {
                return true;
            }
        } else if (option.first == "deadline") {
            if (command.getName() == "show" || command.getName() == "add" || command.getName() == "edit" ||
                command.getName() == "append" || command.getName() == "prepend") {
                return true;
            }
        } else if (option.first == "archived") {
            if (command.getName() == "show" || command.getName() == "find") {
                return true;
            }
        } else if (option.first == "deleted") {
            if (command.getName() == "show" || command.getName() == "find") {
                return true;
            }
        } else if (option.first == "described") {
            if (command.getName() == "add" || command.getName() == "show" || command.getName() == "find" ||
                command.getName() == "clean") {
                return true;
            }
        } else if (option.first == "attached") {
            const std::string name = CommandShortcut::getCommandName(command.getName());
            if (name == "clean" || name == "archive" || name == "status" || name == "queue" || name == "start" ||
                name == "triage" || name == "pause" || name == "block" || name == "complete" || name == "cancel" ||
                name == "set") {
                return true;
            }
        } else if (option.first == "force") {
            const std::string name = CommandShortcut::getCommandName(command.getName());
            if (name == "remove" || name == "move" || name == "copy" || name == "attach" || name == "detach" ||
                name == "empty") {
                return true;
            } else if (name == "list") {
                // TODO: implement accept only for "remove"
                return true;
            }
        } else if (option.first == "force-permanently") {
            const std::string name = CommandShortcut::getCommandName(command.getName());
            if (name == "remove" || name == "empty") {
                return true;
            }
        } else if (option.first == "to") {
            const std::string name = CommandShortcut::getCommandName(command.getName());
            if (name == "move" || name == "copy" || name == "add" || name == "attach" || name == "reassign" ||
                name == "set" || name == Command::COMMAND_AUTOCOMPLETE) {
                return true;
            }
        } else if (option.first == "id") {
            if (CommandShortcut::getCommandName(command.getName()) == "add" ||
                command.getName() == Command::COMMAND_AUTOCOMPLETE) {
                return true;
            }
        } else if (option.first == "create-attached-from-list") {
            if (CommandShortcut::getCommandName(command.getName()) == "add" ||
                command.getName() == Command::COMMAND_AUTOCOMPLETE) {
                return true;
            }
        } else if (option.first == "type") {
            const std::string name = CommandShortcut::getCommandName(command.getName());
            if (name == "show" || name == "add" || name == "edit" || name == "append" || name == "prepend" ||
                command.getName() == Command::COMMAND_AUTOCOMPLETE) {
                return true;
            }
        } else if (option.first == "when") {
            if (CommandShortcut::getCommandName(command.getName()) == "use" ||
                command.getName() == Command::COMMAND_AUTOCOMPLETE) {
                return true;
            }
        } else if (option.first == "no-quit") {
            return true;
        } else if (option.first == "config") {
            // only show
            // TODO: implement edit config
        }

        return false;
    });
}
