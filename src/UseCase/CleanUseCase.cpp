#include "CleanUseCase.h"
#include "../Actions/ShowAction/ShowAction.h"
#include "../Helpers/StringHelpers.h"
#include "../Helpers/TerminalStyle.h"
#include "../List/ListItems/ListItemEntity.h"
#include "../List/ListName.h"

CleanUseCase::CleanUseCase(IOService& ioService,
                           ListItemService& listItemService,
                           ListService& listService,
                           ConfigService& configService,
                           ThemeService& themeService)
  : ioService(ioService)
  , listItemService(listItemService)
  , listService(listService)
  , configService(configService)
  , themeService(themeService)
{
}

void
CleanUseCase::execute(Command& command, ListName& currentList)
{
    if (!command.getArguments().empty()) {
        cleanItems(command, currentList);
        show(currentList);
        return;
    }

    ioService.br();
    std::string message = "Are you sure you want to archive all completed & cancelled from ";
    message += StringHelpers::colorize(currentList.getName(), RED);
    message += " list? (yes/no) ";
    std::string answer = ioService.ask(message);

    if (answer != "yes") {
        ioService.br();
        ioService.message("Action cancelled.");
        ioService.br();
        return;
    }

    listItemService.archiveFinishedItems(currentList, command.hasOption("described"), command.hasOption("attached"));
    ioService.br();
    ioService.success("List cleaned.");
    ioService.br();
    show(currentList);
}

void
CleanUseCase::cleanItems(Command& command, ListName& currentList)
{
    std::vector<std::string> ids = command.getArguments();
    ids.erase(unique(ids.begin(), ids.end()), ids.end());
    // Children of a listed parent go with it
    ids = listItemService.withoutChildrenOfListedParents(ids, currentList);

    ioService.br();
    for (const auto& id : ids) {
        try {
            std::string archivedId = listItemService.clean(id, currentList, command.hasOption("attached"));
            ioService.success("Item with id: " + id + " correctly archived as " + archivedId + ".");
        } catch (std::exception& e) {
            ioService.error("Item with id: " + id + " couldn't be cleaned.");
            ioService.info(e.what());
        }
    }
    ioService.br();
}

void
CleanUseCase::show(ListName& currentList)
{
    ShowAction show(ioService, listService, listItemService, themeService);
    std::vector<ListItemEntity> listItems = listItemService.get(currentList);
    try {
        show.execute(listItems, currentList);
    } catch (std::exception& e) {
        ioService.br();
        ioService.error(e.what());
        ioService.br();
    }
}
