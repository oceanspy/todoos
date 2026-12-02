#pragma once

#include "../Command/Command.h"
#include "../Command/CommandService.h"
#include "../Config/ConfigService.h"
#include "../Help/HelpPrinter.h"
#include "../IOService/IOService.h"
#include "../List/ListItemService.h"
#include "../List/ListItems/ListItemEntity.h"
#include "../List/ListService.h"
#include "../List/Rules/ListRuleEntity.h"
#include "../Themes/ThemeService.h"
#include <optional>
#include <vector>

class ShowUseCase
{
  public:
    ShowUseCase(IOService& ioService,
                HelpPrinter& help,
                CommandService& commandService,
                ConfigService& configService,
                ListService& listService,
                ListItemService& listItemService,
                ThemeService& themeService);
    // appliedRule: the rule that chose currentList, if any
    void execute(Command& command,
                 ListName& currentList,
                 const std::optional<ListRuleEntity>& appliedRule = std::nullopt);

  private:
    IOService& ioService;
    HelpPrinter& help;
    CommandService& commandService;
    ConfigService& configService;
    ListService& listService;
    ListItemService& listItemService;
    ThemeService& themeService;
    void filterListItemsWithOptions(Command& command, std::vector<ListItemEntity>& listItems);
};
