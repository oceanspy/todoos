#include "FindUseCase.h"
#include "../Actions/ShowAction/ShowAction.h"
#include "../List/ListItems/ListItemEntity.h"
#include "../List/ListName.h"

FindUseCase::FindUseCase(IOService& ioService,
                         ConfigService& configService,
                         ListService& listService,
                         ListItemService& listItemService,
                         ThemeService& themeService)
  : ioService(ioService)
  , configService(configService)
  , listService(listService)
  , listItemService(listItemService)
  , themeService(themeService)
{
}

void
FindUseCase::execute(Command& command, ListName& currentList)
{
    // Throws when the list does not exist; currentList is kept for its source
    listService.createListName(currentList.getName(), currentList.getVariant());
    ListName listName = currentList;
    ListName listNameArchive = ListName::createVariant(listName, "archive");
    ListName listNameDelete = ListName::createVariant(listName, "delete");
    ShowAction show(ioService, listService, listItemService, themeService);

    std::string stringSearch;
    for (const std::string& argument : command.getArguments()) {
        stringSearch += argument + " ";
    }

    try {
        std::vector<ListItemEntity> listItems;
        if (command.hasOption("archived")) {
            listItems = listItemService.search(listNameArchive, command.getArguments());

            if (command.hasOption("described")) {
                listItemService.filterDescribed(listItems);
            }

            ioService.br();
            ioService.info("Searching for " + stringSearch + "in archived items...");
            ioService.br();

            show.execute(listItems, listName);
        } else if (command.hasOption("deleted")) {
            listItems = listItemService.search(listNameDelete, command.getArguments());

            if (command.hasOption("described")) {
                listItemService.filterDescribed(listItems);
            }

            ioService.br();
            ioService.info("Searching for " + stringSearch + "in deleted items...");
            ioService.br();

            try {
                show.execute(listItems, listName);
            } catch (std::exception& e) {
                ioService.br();
                ioService.error(e.what());
                ioService.br();
            }
        } else {
            listItems = listItemService.search(listName, command.getArguments());

            if (command.hasOption("described")) {
                listItemService.filterDescribed(listItems);
            }

            ioService.br();
            ioService.info("Searching for " + stringSearch + "...");
            ioService.br();
            try {
                show.execute(listItems, listName);
            } catch (std::exception& e) {
                ioService.br();
                ioService.error(e.what());
                ioService.br();
            }
        }
    } catch (std::exception& e) {
        ioService.br();
        ioService.info("Searching for " + stringSearch + "...");
        ioService.br();
        ioService.error("No item found.");
    }
}
