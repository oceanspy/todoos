#include "ShowUseCase.h"
#include "../Actions/ConfigAction/ConfigAction.h"
#include "../Actions/ShowAction/ShowAction.h"
#include "../Helpers/DateHelpers.h"
#include "../Helpers/StringHelpers.h"
#include "../Helpers/TerminalStyle.h"
#include "../List/ListEntity.h"
#include "../List/ListName.h"

ShowUseCase::ShowUseCase(IOService& ioService,
                         HelpPrinter& help,
                         CommandService& commandService,
                         ConfigService& configService,
                         ListService& listService,
                         ListItemService& listItemService,
                         ThemeService& themeService)
  : ioService(ioService)
  , help(help)
  , commandService(commandService)
  , configService(configService)
  , listService(listService)
  , listItemService(listItemService)
  , themeService(themeService)
{
}

void
ShowUseCase::filterListItemsWithOptions(Command& command, std::vector<ListItemEntity>& listItems)
{
    if (command.hasOption("priority")) {
        try {
            int priority = listItemService.priority().getIdFromName(command.getOption("priority"));
            listItemService.filterPriorityAbove(listItems, priority);
        } catch (std::invalid_argument& e) {
            ioService.br();
            ioService.error(e.what());
            ioService.br();
            return;
        }
    }
    if (command.hasOption("status")) {
        try {
            int status = listItemService.status().getIdFromName(command.getOption("status"));
            listItemService.filterStatus(listItems, { status });
        } catch (std::invalid_argument& e) {
            ioService.br();
            ioService.error(e.what());
            ioService.br();
            return;
        }
    }
    if (command.hasOption("deadline")) {
        try {
            listItemService.filterDeadlineBefore(listItems,
                                                 DateHelpers::relativeDateToTimestamp(command.getOption("deadline")));
            listItemService.filterStatus(listItems, { 0, 1, 2 });
        } catch (std::invalid_argument& e) {
            ioService.br();
            ioService.error(e.what());
            ioService.br();
            return;
        }
    }
    if (command.hasOption("described")) {
        listItemService.filterDescribed(listItems);
    }
}

void
ShowUseCase::execute(Command& command, ListName& currentList, const std::optional<ListRuleEntity>& appliedRule)
{
    if (commandService.hasSubCommand(command) && commandService.getSubCommand(command).getName() == "all") {
        std::vector<ListName> listNames = {};
        std::vector<ListItemEntity> allListItems = {};

        std::vector<ListEntity> lists = listService.get();
        for (const ListEntity& list : lists) {
            ListName listName = listService.createListName(*list.getName(), currentList.getVariant());
            listNames.push_back(listName);

            std::vector<ListItemEntity> listItems = listItemService.get(listName);
            filterListItemsWithOptions(command, listItems);

            for (auto listItem : listItems) {
                allListItems.push_back(listItem);
            }
        }

        ShowAction show(ioService, listService, listItemService, themeService);
        try {
            show.executeMultipleList(allListItems, listNames);
        } catch (std::exception& e) {
            ioService.br();
            ioService.error(e.what());
            ioService.br();
        }

        return;
    }

    if (commandService.hasSubCommand(command) && command.countArguments() >= 1) {
        std::string variant = currentList.getVariant();
        std::vector<ListName> listNames = {};
        std::vector<ListItemEntity> allListItems = {};

        for (std::string listNameStr : command.getArguments()) {
            if (listNameStr.back() == '*') {
                try {
                    std::vector<ListName> listNamesAutocomplete =
                        listService.getAutocompletedLists(listNameStr, variant);
                    listNames.insert(listNames.end(), listNamesAutocomplete.begin(), listNamesAutocomplete.end());
                } catch (std::exception& e) {
                    // do nothing
                }

                continue;
            }

            if (!listService.isListExist(listNameStr)) {
                help.listNotFound(listNameStr);
                return;
            }

            ListName listName = listService.createListName(listNameStr, variant);
            listNames.push_back(listName);
        }

        for (auto listName : listNames) {
            std::vector<ListItemEntity> listItems = listItemService.get(listName);
            filterListItemsWithOptions(command, listItems);

            for (auto listItem : listItems) {
                allListItems.push_back(listItem);
            }
        }

        ShowAction show(ioService, listService, listItemService, themeService);

        try {
            if (listNames.size() > 1) {
                show.executeMultipleList(allListItems, listNames);
            } else {
                show.execute(allListItems, listNames.at(0));
            }
        } catch (std::exception& e) {
            ioService.br();
            ioService.error(e.what());
            ioService.br();
        }

        return;
    }

    if (command.hasOption("help")) {
        help.show();
        return;
    } else if (command.hasOption("version")) {
        ioService.message(HelpPrinter::getVersion());
        return;
    } else if (command.hasOption("config")) {
        ConfigAction config(ioService, commandService, configService, listService);
        config.execute(command);
        return;
    }

    ListName listName = listService.createListName(currentList.getName(), currentList.getVariant());
    ShowAction show(ioService, listService, listItemService, themeService);

    std::vector<ListItemEntity> listItems = listItemService.get(listName);
    filterListItemsWithOptions(command, listItems);

    try {
        show.execute(listItems, listName, true, true, appliedRule ? appliedRule->describeAsSource() : "");
    } catch (std::exception& e) {
        ioService.br();
        ioService.error(e.what());
        ioService.br();
    }
}
