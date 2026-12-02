#pragma once

#include "../Command/Command.h"
#include "../Command/CommandService.h"
#include "../Config/ConfigService.h"
#include "../FileStorage/FileStorageService.h"
#include "../IOService/IOService.h"
#include "../List/ListItemService.h"
#include "../List/ListService.h"
#include "../List/Rules/ListRuleEntity.h"
#include "../Themes/ThemeService.h"
#include <optional>

class SwitchListUseCase
{
  public:
    SwitchListUseCase(IOService& ioService,
                      CommandService& commandService,
                      ListService& listService,
                      ListItemService& listItemService,
                      FileStorageService& fileStorageService,
                      ConfigService& configService,
                      ThemeService& themeService);
    // appliedRule: the rule choosing the list in the current context, if any
    void execute(Command& command,
                 ListName& currentList,
                 const std::optional<ListRuleEntity>& appliedRule = std::nullopt);

  private:
    IOService& ioService;
    CommandService& commandService;
    ListService& listService;
    ListItemService& listItemService;
    FileStorageService& fileStorageService;
    ConfigService& configService;
    ThemeService& themeService;
};
