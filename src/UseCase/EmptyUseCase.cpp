#include "EmptyUseCase.h"
#include "../Actions/ShowAction/ShowAction.h"
#include "../Helpers/StringHelpers.h"
#include "../Helpers/TerminalStyle.h"
#include "../List/ListName.h"

EmptyUseCase::EmptyUseCase(IOService& ioService,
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
EmptyUseCase::execute(Command& command, ListName& currentList)
{
    const bool forPermanently = command.hasOption("force-permanently");
    if (!forPermanently && !command.hasOption("force")) {
        ioService.br();
        ioService.error("Emptying a list needs -f (to the archive, open items cancelled) or -F (deleted for good).");
        ioService.br();
        return;
    }

    ioService.br();
    std::string message = "Are you sure you want to empty ";
    message += StringHelpers::colorize(currentList.getName(), RED);
    message += forPermanently ? " list and delete its items for good? (yes/no) " : " list into its archive? (yes/no) ";
    std::string answer = ioService.ask(message);

    if (answer == "yes") {
        if (forPermanently) {
            listItemService.removeAllPermanently(currentList);
        } else {
            listItemService.archiveAll(currentList);
        }
        ioService.br();
        ioService.success(forPermanently ? "List cleared, items deleted for good." : "List cleared into the archive.");
        ioService.br();

        listService.use(configService.getDefaultList());
        ListName defaultListName =
            listService.createListName(configService.getCurrentListNameStr(), currentList.getVariant());
        ShowAction show(ioService, listService, listItemService, themeService);
        std::vector<ListItemEntity> listItems = listItemService.get(defaultListName);
        try {
            show.execute(listItems, defaultListName);
        } catch (std::exception& e) {
            ioService.br();
            ioService.error(e.what());
            ioService.br();
        }
    } else {
        ioService.br();
        ioService.message("Action cancelled.");
        ioService.br();
    }
}
