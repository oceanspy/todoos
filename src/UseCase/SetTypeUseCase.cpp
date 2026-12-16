#include "SetTypeUseCase.h"
#include "../Actions/ShowAction/ShowAction.h"
#include "../Actions/TypeAction/SetTypeAction.h"

SetTypeUseCase::SetTypeUseCase(IOService& ioService,
                               ListItemService& listItemService,
                               ListService& listService,
                               ThemeService& themeService)
  : ioService(ioService)
  , listItemService(listItemService)
  , listService(listService)
  , themeService(themeService)
{
}

void
SetTypeUseCase::execute(Command& command, ListName& currentList)
{
    SetTypeAction setType(ioService, listItemService);
    setType.execute(command, currentList);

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
