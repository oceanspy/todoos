#include "CommandRouter.h"
#include "../FileDataStorageRepositories/DescriptionRepository.h"
#include "../List/CurrentList.h"
#include "../UseCase/AddItemUseCase.h"
#include "../UseCase/AddListRuleUseCase.h"
#include "../UseCase/AddListUseCase.h"
#include "../UseCase/AppendItemUseCase.h"
#include "../UseCase/ArchiveUseCase.h"
#include "../UseCase/AttachItemUseCase.h"
#include "../UseCase/CleanUseCase.h"
#include "../UseCase/CopyItemUseCase.h"
#include "../UseCase/CopyListUseCase.h"
#include "../UseCase/CurrentListUseCase.h"
#include "../UseCase/DeadlineItemUseCase.h"
#include "../UseCase/DescribeItemUseCase.h"
#include "../UseCase/DetachItemUseCase.h"
#include "../UseCase/DuplicateItemUseCase.h"
#include "../UseCase/EditItemUseCase.h"
#include "../UseCase/EmptyUseCase.h"
#include "../UseCase/FindUseCase.h"
#include "../UseCase/ListRulesUseCase.h"
#include "../UseCase/MoveItemUseCase.h"
#include "../UseCase/MoveListUseCase.h"
#include "../UseCase/PrependItemUseCase.h"
#include "../UseCase/PriorityUseCase.h"
#include "../UseCase/ReassignItemUseCase.h"
#include "../UseCase/RemoveListUseCase.h"
#include "../UseCase/RemoveUseCase.h"
#include "../UseCase/ResetUseCase.h"
#include "../UseCase/RestoreUseCase.h"
#include "../UseCase/SetTypeUseCase.h"
#include "../UseCase/ShowListUseCase.h"
#include "../UseCase/ShowUseCase.h"
#include "../UseCase/StatsUseCase.h"
#include "../UseCase/StatusUseCase.h"
#include "../UseCase/SwitchListUseCase.h"
#include "../UseCase/TypeUseCase.h"

CommandRouter::CommandRouter(IOService& ioService,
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
                             const ListRuleContext& listRuleContext)
  : ioService(ioService)
  , help(help)
  , commandService(commandService)
  , configService(configService)
  , fileStorageService(fileStorageService)
  , listService(listService)
  , listItemService(listItemService)
  , themeService(themeService)
  , descriptionRepository(descriptionRepository)
  , descriptionService(descriptionService)
  , listRuleService(listRuleService)
  , listRuleContext(listRuleContext)
{
}

void
CommandRouter::execute(Command& command, ListName& currentList)
{
    Command subCommand = commandService.getSubCommand(command);

    switch (commandService.list().getCommandId(CommandService::getCommandName(command.getName()))) {
        case CommandRegistry::SHOW:
            ShowUseCase(ioService, help, commandService, configService, listService, listItemService, themeService)
                .execute(command, currentList);
            return;
        case CommandRegistry::ADD: {
            DescribeItemUseCase describeItemUseCase(ioService,
                                                    commandService,
                                                    listItemService,
                                                    listService,
                                                    configService,
                                                    themeService,
                                                    descriptionRepository,
                                                    descriptionService);
            AddItemUseCase(ioService,
                           commandService,
                           listItemService,
                           listService,
                           configService,
                           themeService,
                           describeItemUseCase)
                .execute(command, currentList);
            return;
        }
        case CommandRegistry::EDIT:
            EditItemUseCase(ioService, commandService, listItemService, listService, configService, themeService)
                .execute(command, currentList);
            return;
        case CommandRegistry::APPEND:
            AppendItemUseCase(ioService, commandService, listItemService, listService, configService, themeService)
                .execute(command, currentList);
            return;
        case CommandRegistry::PREPEND:
            PrependItemUseCase(ioService, commandService, listItemService, listService, configService, themeService)
                .execute(command, currentList);
            return;
        case CommandRegistry::DEADLINE:
            DeadlineItemUseCase(ioService, commandService, listItemService, listService, configService, themeService)
                .execute(command, currentList);
            return;
        case CommandRegistry::FIND:
            FindUseCase(ioService, configService, listService, listItemService, themeService)
                .execute(command, currentList);
            return;
        case CommandRegistry::PRIORITY:
            PriorityUseCase(ioService, listItemService, listService, configService, themeService)
                .execute(command, currentList, "set");
            return;
        case CommandRegistry::INCREASE:
            PriorityUseCase(ioService, listItemService, listService, configService, themeService)
                .execute(command, currentList, "increase");
            return;
        case CommandRegistry::DECREASE:
            PriorityUseCase(ioService, listItemService, listService, configService, themeService)
                .execute(command, currentList, "decrease");
            return;
        case CommandRegistry::TYPE:
            TypeUseCase(ioService, listItemService).execute(command);
            return;
        case CommandRegistry::SET:
            SetTypeUseCase(ioService, listItemService, listService, themeService).execute(command, currentList);
            return;
        case CommandRegistry::STATUS:
            StatusUseCase(ioService, listItemService, listService, configService, themeService)
                .setStatus(command, currentList);
            return;
        case CommandRegistry::QUEUE:
            StatusUseCase(ioService, listItemService, listService, configService, themeService)
                .editStatus(command, currentList, StatusService::QUEUED);
            return;
        case CommandRegistry::START:
            StatusUseCase(ioService, listItemService, listService, configService, themeService)
                .editStatus(command, currentList, StatusService::STARTED);
            return;
        case CommandRegistry::TRIAGE:
            StatusUseCase(ioService, listItemService, listService, configService, themeService)
                .editStatus(command, currentList, StatusService::TRIAGED);
            return;
        case CommandRegistry::PAUSE:
            StatusUseCase(ioService, listItemService, listService, configService, themeService)
                .editStatus(command, currentList, StatusService::PAUSED);
            return;
        case CommandRegistry::BLOCKED:
            StatusUseCase(ioService, listItemService, listService, configService, themeService)
                .editStatus(command, currentList, StatusService::BLOCKED);
            return;
        case CommandRegistry::COMPLETE:
            StatusUseCase(ioService, listItemService, listService, configService, themeService)
                .editStatus(command, currentList, StatusService::COMPLETED);
            return;
        case CommandRegistry::CANCEL:
            StatusUseCase(ioService, listItemService, listService, configService, themeService)
                .editStatus(command, currentList, StatusService::CANCELLED);
            return;
        case CommandRegistry::RESET:
            ResetUseCase(ioService, listItemService, listService, configService, themeService)
                .execute(command, currentList);
            return;
        case CommandRegistry::REMOVE:
            RemoveUseCase(ioService, listItemService, listService, configService, themeService, descriptionRepository)
                .execute(command, currentList);
            return;
        case CommandRegistry::ARCHIVE:
            ArchiveUseCase(ioService, listItemService, listService, configService, themeService)
                .execute(command, currentList);
            return;
        case CommandRegistry::RESTORE:
            RestoreUseCase(ioService, listItemService, listService, configService, themeService)
                .execute(command, currentList);
            return;
        case CommandRegistry::MOVE: {
            MoveItemUseCase(ioService, commandService, listService, listItemService, configService, themeService)
                .execute(command, currentList);
            return;
        }
        case CommandRegistry::COPY:
            CopyItemUseCase(ioService, listService, listItemService, configService, themeService)
                .execute(command, currentList);
            return;
        case CommandRegistry::DUPLICATE:
            DuplicateItemUseCase(ioService, listService, listItemService, configService, themeService)
                .execute(command, currentList);
            return;
        case CommandRegistry::ATTACH:
            AttachItemUseCase(ioService, listItemService, listService, themeService).execute(command, currentList);
            return;
        case CommandRegistry::DETACH:
            DetachItemUseCase(ioService, listItemService, listService, themeService).execute(command, currentList);
            return;
        case CommandRegistry::REASSIGN:
            ReassignItemUseCase(ioService, listItemService, listService, themeService).execute(command, currentList);
            return;
        case CommandRegistry::EMPTY:
            EmptyUseCase(ioService, listItemService, listService, configService, themeService)
                .execute(command, currentList);
            return;
        case CommandRegistry::CLEAN:
            CleanUseCase(ioService, listItemService, listService, configService, themeService)
                .execute(command, currentList);
            return;
        case CommandRegistry::LIST:

            if (commandService.isCommand(subCommand, "show")) {
                ShowListUseCase(ioService, listService, configService, themeService).execute(subCommand);
            } else if (commandService.isCommand(subCommand, "add")) {
                AddListUseCase(ioService, listService, fileStorageService, configService, themeService)
                    .execute(subCommand);
            } else if (commandService.isCommand(subCommand, "remove")) {
                RemoveListUseCase(ioService, listService, fileStorageService, configService, themeService)
                    .execute(subCommand);
            } else if (commandService.isCommand(subCommand, "move")) {
                MoveListUseCase(ioService,
                                commandService,
                                listService,
                                listItemService,
                                fileStorageService,
                                configService,
                                themeService,
                                descriptionService)
                    .execute(subCommand);
            } else if (commandService.isCommand(subCommand, "copy")) {
                CopyListUseCase(
                    ioService, listService, listItemService, fileStorageService, configService, themeService)
                    .execute(subCommand);
            } else if (commandService.isCommand(subCommand, "rules")) {
                ListRulesUseCase(ioService, listRuleService, listRuleContext).execute(subCommand);
            } else if (commandService.isCommand(subCommand, "current")) {
                CurrentListUseCase(ioService, configService).execute(subCommand, currentList);
            } else {
                help.commandNotFound();
            }

            return;
        case CommandRegistry::USE:
            if (command.hasOption("when")) {
                AddListRuleUseCase(ioService, listRuleService, listRuleContext).execute(command);
                return;
            }
            SwitchListUseCase(ioService,
                              commandService,
                              listService,
                              listItemService,
                              fileStorageService,
                              configService,
                              themeService)
                .execute(command,
                         currentList,
                         CurrentList(configService, listRuleService, listRuleContext).getAppliedRule(command));
            return;
        case CommandRegistry::STATS:
            StatsUseCase(ioService, configService, listItemService, themeService, listService)
                .execute(command, currentList);
            return;
        case CommandRegistry::DESCRIBE:
            DescribeItemUseCase(ioService,
                                commandService,
                                listItemService,
                                listService,
                                configService,
                                themeService,
                                descriptionRepository,
                                descriptionService)
                .execute(subCommand, currentList);
            return;
        default:
            help.commandNotFound();
            break;
    }
}
