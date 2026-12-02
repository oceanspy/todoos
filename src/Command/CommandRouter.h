#ifndef COMMANDROUTER_H
#define COMMANDROUTER_H

#include <filesystem>

#include "../Command/Command.h"
#include "../Command/CommandService.h"
#include "../Command/SmartCommand.h"
#include "../Config/ConfigService.h"
#include "../Describe/DescriptionService.h"
#include "../FileDataStorageRepositories/DescriptionRepository.h"
#include "../FileStorage/FileStorageService.h"
#include "../Help/HelpPrinter.h"
#include "../IOService/IOService.h"
#include "../List/ListItemService.h"
#include "../List/ListName.h"
#include "../List/ListService.h"
#include "../List/Rules/ListRuleContext.h"
#include "../List/Rules/ListRuleService.h"
#include "../Themes/ThemeService.h"

class CommandRouter
{
  public:
    CommandRouter(IOService& ioService,
                  HelpPrinter& help,
                  CommandService& commandService,
                  ConfigService& configService,
                  FileStorageService& fileStorageService,
                  ListService& listService,
                  ListItemService& listItemService,
                  ThemeService& themeService,
                  DescriptionRepository& descriptionRepository,
                  DescriptionService& descriptionService,
                  ListRuleService& listRuleService,
                  const ListRuleContext& listRuleContext);

    void execute(Command& command, ListName& currentList);

  private:
    IOService& ioService;
    HelpPrinter& help;
    CommandService& commandService;
    ConfigService& configService;
    std::filesystem::path currentListFilePath;
    FileStorageService& fileStorageService;
    ListService& listService;
    ListItemService& listItemService;
    ThemeService& themeService;
    DescriptionRepository& descriptionRepository;
    DescriptionService& descriptionService;
    ListRuleService& listRuleService;
    const ListRuleContext& listRuleContext;
};

#endif // COMMANDROUTER_H
