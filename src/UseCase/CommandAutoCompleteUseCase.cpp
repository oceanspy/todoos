#include "CommandAutoCompleteUseCase.h"
#include "TypeUseCase.h"

CommandAutoCompleteUseCase::CommandAutoCompleteUseCase(IOService& ioService,
                                                       CommandService& commandService,
                                                       ListService& listService,
                                                       ListItemService& listItemService,
                                                       ListRuleService& listRuleService)
  : ioService(ioService)
  , commandService(commandService)
  , listService(listService)
  , listItemService(listItemService)
  , listRuleService(listRuleService)
{
}

bool
CommandAutoCompleteUseCase::execute(Command& command, ListName& currentList)
{
    if (!CommandService::isCommand(command, Command::COMMAND_AUTOCOMPLETE)) {
        return false;
    }

    // An option name is being typed: "--..." suggests the long names, "-..." the short ones
    std::vector<std::string> arguments = command.getArguments();
    if (!arguments.empty() && arguments.back().starts_with("-") && arguments.back().find(' ') == std::string::npos) {
        if (arguments.back().starts_with("--")) {
            ioService.print(commandService.options().getLongNamesAsString());
        } else {
            ioService.print(commandService.options().getShortNamesAsString());
        }
        return true;
    }

    ListName listName = currentList;

    // Autocomplete for options
    // An option only stops the autocompletion while its value is still being typed (empty or not valid yet),
    // otherwise the next options and the sub command are autocompleted.
    if (!command.getOptions().empty()) {
        if (command.hasOption("list") && !listService.isListExist(command.getOption("list"))) {
            try {
                autocompleteOptionList(command, "list");
            } catch (std::exception& e) {
                return true;
            }
            return true;
        } else if (command.hasOption("create-attached-from-list") &&
                   !listService.isListExist(command.getOption("create-attached-from-list"))) {
            // add --create-attached-from-list {list}: the source list of the attached items
            try {
                autocompleteOptionList(command, "create-attached-from-list");
            } catch (std::exception& e) {
                return true;
            }
            return true;
        } else if (command.hasOption("id") && command.getOption("id").empty()) {
            // add --id {id}: a new id is typed, nothing to suggest
            return true;
        } else if (command.hasOption("to") && isReassign(command) && command.getOption("to").empty()) {
            // reassign --to {newId}: a new id is typed, nothing to suggest
            return true;
        } else if (command.hasOption("to") && isItemIdTarget(command) &&
                   !isValidListItemId(command.getOption("to"), listName)) {
            // add / attach --to {id}: the target is a parent item of the current list; set --to {id}: an item
            try {
                std::vector<ListName> listNames = { listName };
                showListItemId(listNames);
            } catch (std::exception& e) {
                return true;
            }
            return true;
        } else if (command.hasOption("to") && !isReassign(command) && !isItemIdTarget(command) &&
                   !listService.isListExist(command.getOption("to"))) {
            try {
                autocompleteOptionList(command, "to");
            } catch (std::exception& e) {
                return true;
            }
            return true;
        } else if (command.hasOption("when") && command.getOption("when").find(':') == std::string::npos) {
            // use {list} --when {type}:{value}: the rule types
            ioService.print(ListRuleEntity::TYPE_DIR + ":");
            return true;
        } else if (command.hasOption("priority") &&
                   !listItemService.priority().isNameValid(command.getOption("priority"))) {
            try {
                std::vector<ListName> listNames = { listName };
                autocompletePriority(command, listNames);
            } catch (std::exception& e) {
                return true;
            }
            return true;
        } else if (command.hasOption("type") && !listItemService.type().isSlugValid(command.getOption("type"))) {
            // add / edit / append / prepend --type {type}
            ioService.print(listItemService.type().getSlugsAsString());
            return true;
        } else if (command.hasOption("status") && !listItemService.status().isNameValid(command.getOption("status"))) {
            try {
                std::vector<ListName> listNames = { listName };
                autocompleteStatus(command, listNames);
            } catch (std::exception& e) {
                return true;
            }
            return true;
        } else if (command.hasOption("deadline") && !isValidDeadline(command.getOption("deadline"))) {
            try {
                ioService.print(getDeadline());
            } catch (std::exception& e) {
                return true;
            }
            return true;
        }
    }

    // All base commands if nothing is already given
    if (!commandService.hasSubCommand(command)) {
        try {
            autocompleteBase();
        } catch (std::exception& e) {
            return true;
        }
        return true;
    }

    Command firstSubCommand = commandService.getSubCommand(command);
    std::string firstSubCommandName = CommandService::getCommandName(firstSubCommand.getName());
    if (!commandService.isValid(firstSubCommand) && !commandService.hasSubCommand(firstSubCommand) &&
        commandService.isBeginningOfCommand(firstSubCommand)) {
        autocompleteBase();
        return true;
    }

    if (CommandService::isCommand(firstSubCommand, "show")) {
        try {
            autocompleteListIndefinitely(firstSubCommand);
        } catch (std::exception& e) {
            return true;
        }

        return true;
    } else if (CommandService::isCommand(firstSubCommand, "add")) {
        return true;
    } else if (CommandService::isCommand(firstSubCommand, "append") ||
               CommandService::isCommand(firstSubCommand, "prepend")) {
        try {
            std::vector<ListName> listNames = { listName };
            autocompleteId(firstSubCommand, listNames);
        } catch (std::exception& e) {
            return true;
        }
        return true;
    } else if (CommandService::isCommand(firstSubCommand, "describe") ||
               CommandService::isCommand(firstSubCommand, "reassign")) {
        try {
            std::vector<ListName> listNames = { listName };
            autocompleteId(firstSubCommand, listNames);
        } catch (std::exception& e) {
            return true;
        }
        return true;
    } else if (CommandService::isCommand(firstSubCommand, "edit")) {
        if (!commandService.hasSubCommand(firstSubCommand)) {
            try {
                std::vector<ListName> listNames = { listName };
                autocompleteId(firstSubCommand, listNames);
            } catch (std::exception& e) {
                return true;
            }
            return true;
        }

        Command secondSubCommand = commandService.getSubCommand(firstSubCommand);

        if (!isValidListItemId(secondSubCommand.getName(), listName)) {
            try {
                std::vector<ListName> listNames = { listName };
                autocompleteId(firstSubCommand, listNames);
            } catch (std::exception& e) {
                return true;
            }
            return true;
        }

        // edit {id} {value}: the new value is already given, nothing to suggest
        if (commandService.hasSubCommand(secondSubCommand)) {
            return true;
        }

        try {
            ListItemEntity listItemEntity = listItemService.find(secondSubCommand.getName(), listName);
            if (!(*listItemEntity.getId()).empty()) {
                std::string value = *listItemEntity.getValue();
                std::string escapedValue = StringHelpers::escapeChar(value, ' ');
                ioService.print("\"" + escapedValue + "\"");
                return true;
            }
        } catch (std::exception& e) {
        }

        return true;
    } else if (CommandService::isCommand(firstSubCommand, "deadline")) {
        std::string deadline = getDeadline();
        if (!commandService.hasSubCommand(firstSubCommand)) {
            ioService.print(deadline);
            return true;
        }

        if (commandService.hasSubCommand(firstSubCommand)) {
            Command secondSubCommand = commandService.getSubCommand(firstSubCommand);
            if (!StringHelpers::containsWord(deadline, secondSubCommand.getName()) &&
                !DateHelpers::isDateValidFromUser(secondSubCommand.getName())) {
                ioService.print(deadline);
                return true;
            }
            std::vector<ListName> listNames = { listName };
            autocompleteIdIndefinitely(secondSubCommand, listNames);
            return true;
        }
        ioService.print(deadline);

        try {
            std::vector<ListName> listNames = { listName };
            autocompleteId(firstSubCommand, listNames);
        } catch (std::exception& e) {
            return true;
        }

        return true;
    } else if (CommandService::isCommand(firstSubCommand, "remove") ||
               CommandService::isCommand(firstSubCommand, "archive") ||
               CommandService::isCommand(firstSubCommand, "clean") ||
               CommandService::isCommand(firstSubCommand, "attach") ||
               CommandService::isCommand(firstSubCommand, "detach") ||
               CommandService::isCommand(firstSubCommand, "queue") ||
               CommandService::isCommand(firstSubCommand, "start") ||
               CommandService::isCommand(firstSubCommand, "pause") ||
               CommandService::isCommand(firstSubCommand, "triage") ||
               CommandService::isCommand(firstSubCommand, "block") ||
               CommandService::isCommand(firstSubCommand, "complete") ||
               CommandService::isCommand(firstSubCommand, "cancel") ||
               CommandService::isCommand(firstSubCommand, "reset") ||
               CommandService::isCommand(firstSubCommand, "increase") ||
               CommandService::isCommand(firstSubCommand, "decrease")) {
        try {
            std::vector<ListName> listNames = { listName };
            autocompleteIdIndefinitely(firstSubCommand, listNames);
        } catch (std::exception& e) {
            return true;
        }

        return true;
    } else if (CommandService::isCommand(firstSubCommand, "restore")) {
        try {
            ListName listNameArchive = ListName::createVariant(listName, "archive");
            ListName listNameDelete = ListName::createVariant(listName, "delete");
            std::vector<ListName> listNames = { listNameArchive, listNameDelete };
            autocompleteIdIndefinitely(firstSubCommand, listNames);
        } catch (std::exception& e) {
            return true;
        }

        return true;
    } else if (CommandService::isCommand(firstSubCommand, "priority")) {
        try {
            std::vector<ListName> listNames = { listName };
            autocompletePriority(firstSubCommand, listNames);
        } catch (std::exception& e) {
            return true;
        }

        return true;
    } else if (CommandService::isCommand(firstSubCommand, "type")) {
        autocompleteTypeCatalogue(firstSubCommand);
        return true;
    } else if (CommandService::isCommand(firstSubCommand, "set")) {
        try {
            std::vector<ListName> listNames = { listName };
            autocompleteType(firstSubCommand, listNames);
        } catch (std::exception& e) {
            return true;
        }

        return true;
    } else if (CommandService::isCommand(firstSubCommand, "status")) {
        try {
            std::vector<ListName> listNames = { listName };
            autocompleteStatus(firstSubCommand, listNames);
        } catch (std::exception& e) {
            return true;
        }

        return true;
    } else if (CommandService::isCommand(firstSubCommand, "list")) {
        try {
            autocompleteListActions(firstSubCommand, command);
        } catch (std::exception& e) {
            return true;
        }

        return true;
    } else if (CommandService::isCommand(firstSubCommand, "use")) {
        try {
            std::vector<ListName> listNames = { listName };
            autocompleteUseList(firstSubCommand);
        } catch (std::exception& e) {
            return true;
        }

        return true;
    } else if (CommandService::isCommand(firstSubCommand, "move") ||
               CommandService::isCommand(firstSubCommand, "copy")) {
        try {
            std::vector<ListName> listNames = { listName };
            autocompleteIdIndefinitely(firstSubCommand, listNames);
        } catch (std::exception& e) {
            return true;
        }

        return true;
    } else if (CommandService::isCommand(firstSubCommand, "duplicate")) {
        try {
            std::vector<ListName> listNames = { listName };
            autocompleteMoveList(firstSubCommand, listNames);
        } catch (std::exception& e) {
            return true;
        }

        return true;
    }
    return true;
}

void
CommandAutoCompleteUseCase::getAllLists(std::string& listString)
{
    std::vector<ListEntity> lists = listService.get();
    for (const ListEntity& list : lists) {
        if (!listString.empty()) {
            listString += " ";
        }
        listString += *list.getName();
    }
}

void
CommandAutoCompleteUseCase::autocompleteOptionList(Command& command, const std::string& optionName)
{
    std::string listString;
    getAllLists(listString);
    std::string temp = command.getLastCommandInput();

    // get last word of the raw command
    std::string lastWord = temp.substr(temp.find_last_of(" ") + 1);
    if (!StringHelpers::containsWord(listString, lastWord) &&
        (!StringHelpers::containsWord(listString, command.getOptions().at(optionName)))) {
        ioService.print(listString);
    }
}

void
CommandAutoCompleteUseCase::autocompleteBase()
{
    ioService.print(commandService.getMainCommandListAsString());
}

void
CommandAutoCompleteUseCase::autocompletePriority(const Command& firstSubCommand, std::vector<ListName>& listNames)
{
    std::string priorityList = listItemService.priority().getNamesAsString();

    if (commandService.hasSubCommand(firstSubCommand)) {
        Command secondSubCommand = commandService.getSubCommand(firstSubCommand);
        if (!StringHelpers::containsWord(priorityList, secondSubCommand.getName())) {
            ioService.print(priorityList);
            return;
        }
        autocompleteIdIndefinitely(secondSubCommand, listNames);
        return;
    }
    ioService.print(priorityList);
}

void
CommandAutoCompleteUseCase::autocompleteType(const Command& firstSubCommand, std::vector<ListName>& listNames)
{
    // set {type} --to {ids}: the types; after the type, nothing until --to (which suggests the ids), then the
    // other ids
    const std::string typeList = listItemService.type().getSlugsAsString();

    if (commandService.hasSubCommand(firstSubCommand)) {
        Command secondSubCommand = commandService.getSubCommand(firstSubCommand);
        if (!StringHelpers::containsWord(typeList, secondSubCommand.getName())) {
            ioService.print(typeList);
            return;
        }
        if (secondSubCommand.hasOption("to")) {
            autocompleteIdIndefinitely(secondSubCommand, listNames);
        }
        return;
    }
    ioService.print(typeList);
}

void
CommandAutoCompleteUseCase::autocompleteTypeCatalogue(Command typeCommand)
{
    // type list | type add {slug} {color} [{name}] | type remove {slug}
    const std::string actions = TypeUseCase::ACTIONS;
    const std::vector<std::string> arguments = typeCommand.getArguments();
    if (arguments.empty() || (arguments.size() == 1 && !StringHelpers::containsWord(actions, arguments.at(0)))) {
        ioService.print(actions);
        return;
    }

    const std::string& action = arguments.at(0);
    if (action == "remove") {
        std::string slugs;
        for (const std::string& slug : listItemService.type().getRemovableSlugs()) {
            slugs += slug + " ";
        }
        if (arguments.size() == 1 || (arguments.size() == 2 && !StringHelpers::containsWord(slugs, arguments.at(1)))) {
            ioService.print(slugs);
        }
    } else if (action == "add" && arguments.size() >= 2 &&
               (arguments.size() == 2 || TypeEntity::toColorName(arguments.at(2)).empty()) && arguments.size() <= 3) {
        // the slug is typed, then the color
        std::string colors;
        for (const std::string& colorName : TypeEntity::COLOR_NAMES) {
            colors += TypeEntity::toColorInput(colorName) + " ";
        }
        ioService.print(colors);
    }
}

void
CommandAutoCompleteUseCase::autocompleteStatus(const Command& firstSubCommand, std::vector<ListName>& listNames)
{
    std::string statusList = listItemService.status().getCommandNamesAsString();

    if (commandService.hasSubCommand(firstSubCommand)) {
        Command secondSubCommand = commandService.getSubCommand(firstSubCommand);
        if (!StringHelpers::containsWord(statusList, secondSubCommand.getName())) {
            ioService.print(statusList);
            return;
        }
        autocompleteIdIndefinitely(secondSubCommand, listNames);
        return;
    }
    ioService.print(statusList);
}

void
CommandAutoCompleteUseCase::autocompleteMoveList(const Command& firstSubCommand, std::vector<ListName>& listNames)
{
    std::string listString;
    getAllLists(listString);
    if (!commandService.hasSubCommand(firstSubCommand)) {
        ioService.print(listString);
        return;
    }

    if (commandService.hasSubCommand(firstSubCommand)) {
        Command secondSubCommand = commandService.getSubCommand(firstSubCommand);
        if (!StringHelpers::containsWord(listString, secondSubCommand.getName())) {
            ioService.print(listString);
            return;
        }
        autocompleteIdIndefinitely(secondSubCommand, listNames);
        return;
    }
    ioService.print(listString);
}

void
CommandAutoCompleteUseCase::autocompleteListActions(const Command& firstSubCommand, Command& command)
{
    std::string listActions = "add rename remove show copy rules";

    if (!commandService.hasSubCommand(firstSubCommand)) {
        ioService.print(listActions);
        return;
    }

    Command secondSubCommand = commandService.getSubCommand(firstSubCommand);

    if (!StringHelpers::containsWord(listActions, secondSubCommand.getName()) &&
        StringHelpers::isBeginningOfAnyWords(listActions, secondSubCommand.getName())) {
        ioService.print(listActions);
        return;
    }

    Command thirdSubCommand = commandService.getSubCommand(secondSubCommand);
    if (CommandService::isCommand(secondSubCommand, "add")) {
        return;
    } else if (CommandService::isCommand(secondSubCommand, "rules")) {
        autocompleteListRules(secondSubCommand);
        return;
    } else if (CommandService::isCommand(secondSubCommand, "rename") ||
               CommandService::isCommand(secondSubCommand, "remove") ||
               CommandService::isCommand(secondSubCommand, "copy")) {
        std::string listString;
        getAllLists(listString);
        std::string temp = command.getLastCommandInput();

        // get last word of the raw command
        std::string lastWord = temp.substr(temp.find_last_of(" ") + 1);
        if (!StringHelpers::containsWord(listString, lastWord) &&
            !StringHelpers::containsWord(listString, thirdSubCommand.getName())) {
            ioService.print(listString);
        }
    }
}

void
CommandAutoCompleteUseCase::autocompleteListRules(Command rulesCommand)
{
    std::string rulesActions = "remove pause resume";
    std::vector<std::string> arguments = rulesCommand.getArguments();

    if (arguments.empty() || (!StringHelpers::containsWord(rulesActions, arguments.at(0)) && arguments.size() == 1)) {
        ioService.print(rulesActions);
        return;
    }

    if (arguments.size() <= 2 && StringHelpers::containsWord(rulesActions, arguments.at(0))) {
        std::string ids;
        for (const ListRuleEntity& rule : listRuleService.get()) {
            if (arguments.size() == 2 && arguments.at(1) == rule.getId()) {
                return;
            }
            ids += (ids.empty() ? "" : " ") + rule.getId();
        }
        ioService.print(ids);
    }
}

void
CommandAutoCompleteUseCase::autocompleteListIndefinitely(const Command& firstSubCommand)
{
    std::string listString;
    getAllLists(listString);
    ioService.print(listString);
}

void
CommandAutoCompleteUseCase::autocompleteUseList(const Command& firstSubCommand)
{
    Command secondSubCommand = commandService.getSubCommand(firstSubCommand);
    std::string listString;
    getAllLists(listString);
    if (!StringHelpers::containsWord(listString, secondSubCommand.getName())) {
        ioService.print(listString);
    }
}

void
CommandAutoCompleteUseCase::showListItemId(std::vector<ListName>& listNames)
{
    std::string listItemIds;
    for (auto listName : listNames) {
        std::vector<ListItemEntity> listItems = listItemService.get(listName);
        for (const ListItemEntity& list : listItems) {
            if (!listItemIds.empty()) {
                listItemIds += " ";
            }
            listItemIds += *list.getId();
        }
    }

    ioService.print(listItemIds);
}

bool
CommandAutoCompleteUseCase::isReassign(Command& command)
{
    if (!commandService.hasSubCommand(command)) {
        return false;
    }

    Command subCommand = commandService.getSubCommand(command);
    return CommandService::isCommand(subCommand, "reassign");
}

bool
CommandAutoCompleteUseCase::isItemIdTarget(Command& command)
{
    if (!commandService.hasSubCommand(command)) {
        return false;
    }

    Command subCommand = commandService.getSubCommand(command);
    return CommandService::isCommand(subCommand, "add") || CommandService::isCommand(subCommand, "attach") ||
           CommandService::isCommand(subCommand, "set");
}

bool
CommandAutoCompleteUseCase::isValidListItemId(std::string id, ListName& listName)
{
    try {
        ListItemEntity listItemEntity = listItemService.find(id, listName);
        if (!(*listItemEntity.getId()).empty()) {
            return true;
        }
    } catch (std::exception& e) {
    }

    return false;
}

void
CommandAutoCompleteUseCase::autocompleteId(const Command& firstSubCommand, std::vector<ListName>& listNames)
{
    if (commandService.hasSubCommand(firstSubCommand)) {
        Command subSubCommand = commandService.getSubCommand(firstSubCommand);
        for (auto listName : listNames) {
            if (isValidListItemId(subSubCommand.getName(), listName)) {
                return;
            }
        }
    }
    showListItemId(listNames);
}

void
CommandAutoCompleteUseCase::autocompleteIdIndefinitely(const Command& firstSubCommand, std::vector<ListName>& listNames)
{
    if (commandService.hasSubCommand(firstSubCommand)) {
        Command subSubCommand = commandService.getSubCommand(firstSubCommand);
        try {
            for (auto listName : listNames) {
                ListItemEntity listItemEntity = listItemService.find(subSubCommand.getName(), listName);
            }
        } catch (std::exception& e) {
        }
    }
    showListItemId(listNames);
}

bool
CommandAutoCompleteUseCase::isStartOfCommand(std::string listOfCommandNames, std::string partialCommandName)
{
    std::vector<std::string> commandNames = StringHelpers::split(listOfCommandNames, ' ');
    for (const std::string& commandName : commandNames) {
        if (commandName.compare(0, partialCommandName.size(), partialCommandName) == 0) {
            return true;
        }
    }
    return false;
}

bool
CommandAutoCompleteUseCase::isValidDeadline(const std::string& deadline)
{
    if (deadline.empty()) {
        return false;
    }

    if (StringHelpers::containsWord(getDeadline(), deadline)) {
        return true;
    }

    try {
        return DateHelpers::isDateValidFromUser(deadline);
    } catch (std::exception& e) {
        return false;
    }
}

std::string
CommandAutoCompleteUseCase::getDeadline()
{
    return "today tomorrow monday tuesday wednesday thursday friday saturday sunday next-week next-month next-year "
           "reset";
}
