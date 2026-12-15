#pragma once

#include "../Command/Command.h"
#include "../Config/ConfigService.h"
#include "../IOService/IOService.h"
#include "../List/ListItemService.h"
#include "../List/ListService.h"
#include "../Themes/ThemeService.h"

class CleanUseCase
{
  public:
    CleanUseCase(IOService& ioService,
                 ListItemService& listItemService,
                 ListService& listService,
                 ConfigService& configService,
                 ThemeService& themeService);
    void execute(Command& command, ListName& currentList);

  private:
    // clean {ids}: archives the listed items, when completed / cancelled
    void cleanItems(Command& command, ListName& currentList);
    void show(ListName& currentList);

  private:
    IOService& ioService;
    ListItemService& listItemService;
    ListService& listService;
    ConfigService& configService;
    ThemeService& themeService;
};
