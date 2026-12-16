#include "src/Command/Command.h"
#include "src/Command/CommandRouter.h"
#include "src/Command/CommandService.h"
#include "src/Command/CommandValidation.h"
#include "src/Config/ConfigService.h"
#include "src/Describe/DescriptionService.h"
#include "src/FileDataStorageRepositories/ConfigRepository.h"
#include "src/FileDataStorageRepositories/DescriptionRepository.h"
#include "src/FileDataStorageRepositories/ListItemRepository.h"
#include "src/FileDataStorageRepositories/ListRepository.h"
#include "src/FileDataStorageRepositories/ListRuleRepository.h"
#include "src/FileStorage/FileStorageService.h"
#include "src/Help/HelpPrinter.h"
#include "src/Helpers/PathHelpers.h"
#include "src/IOService/IOService.h"
#include "src/Init/AppInitialization.h"
#include "src/Init/AppInstallation.h"
#include "src/List/CurrentList.h"
#include "src/List/ListItemService.h"
#include "src/List/ListService.h"
#include "src/Serializers/ConfSerializer.h"
#include "src/Serializers/CsvSerializer.h"
#include "src/Serializers/JsonSerializer.h"
#include "src/UseCase/CommandAutoCompleteUseCase.h"
#include <clocale>
#include <stdexcept>

int
main(int argc, const char* argv[])
{
    std::setlocale(LC_CTYPE, "");

    // ----
    // Configuration initialization
    std::string channel = IOService::CLI;
    IOService ioService = IOService(channel);
    HelpPrinter help = HelpPrinter(ioService);
    ConfSerializer confService = ConfSerializer(ioService);
    JsonSerializer jsonService = JsonSerializer(ioService);
    CsvSerializer csvService = CsvSerializer(ioService);

    // ----
    // Input sanitization ACL
    auto commandRegistry = CommandRegistry();
    auto commandOption = CommandOption();
    auto commandService = CommandService(commandRegistry, commandOption);
    CommandValidation commandValidation(commandOption, argc, argv);
    try {
        commandValidation.make();
    } catch (const std::exception& e) {
        // we avoid printing if it is an autocomplete
        // can't use commandService.isCommand since it didn't pass validation
        if (argc > 1 && std::string(argv[1]) == Command::COMMAND_AUTOCOMPLETE) {
            return 1;
        }

        help.commandNotFound();
        return 1;
    }
    auto command = Command::createFromValidation(commandValidation);

    // ----
    // Autocorrect command for common mistakes or allowed shortcuts
    SmartCommand smartCommand = SmartCommand();
    command = smartCommand.apply(command);

    // ----
    // Verify command is valid
    if (!commandService.isValid(command)) {
        help.commandNotFoundSkipCommandAutocomplete(command);
        return 1;
    }

    if (!CommandService::isCommandValidWithOption(command)) {
        help.commandOptionNotSupportedSkipCommandAutocomplete(command);
        return 1;
    }

    // ----
    // Program initialization and first launch
    std::filesystem::path homeDir;
    try {
        homeDir = PathHelpers::getHomeDir();
    } catch (const std::runtime_error&) {
        if (!CommandService::isCommand(command, Command::COMMAND_AUTOCOMPLETE)) {
            ioService.error("No home directory found: set the HOME environment variable.");
        }
        return 1;
    }
    AppInitialization init = AppInitialization(ioService, homeDir);
    AppInstallation installation = AppInstallation(ioService, jsonService, csvService, confService, init);
    if (installation.isNew()) {
        if (CommandService::isCommand(command, Command::COMMAND_AUTOCOMPLETE)) {
            return 0;
        }

        installation.make();
        ioService.br();
    }

    // ----
    // Configuration initialization
    ConfigRepository configRepository = ConfigRepository(&confService, init.getConfigFilePath());
    ConfigRepository cacheRepository = ConfigRepository(&confService, init.getCacheFilePath());
    ConfigService configService = ConfigService(ioService, init, configRepository, cacheRepository);

    // ----
    // Storage initialization
    FileStorageService fileStorageService = FileStorageService(ioService, configService);
    DataSerializerInterface* fileDataStorageServicePtr;
    if (configService.getFileDataStorageType() == FileStorageService::CSV) {
        fileDataStorageServicePtr = &csvService;
    } else if (configService.getFileDataStorageType() == FileStorageService::JSON) {
        fileDataStorageServicePtr = &jsonService;
    } else {
        ioService.error("File data storage type not supported.");
        return 1;
    }

    // ----
    // Dependencies initialization
    EventBus bus = EventBus();
    PriorityService priorityService = PriorityService();
    StatusService statusService = StatusService();
    DescriptionRepository descriptionRepository = DescriptionRepository(configService.getDescriptionsDirPath());
    DescriptionService descriptionService = DescriptionService(init.getCacheDirPath(), descriptionRepository);
    ListItemRepository listItemRepository =
        ListItemRepository(configService, fileDataStorageServicePtr, priorityService, statusService);
    ListItemService listItemService = ListItemService(
        ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
    ListRepository listRepository = ListRepository(configService, &jsonService);
    ListService listService = ListService(ioService, configService, listRepository, bus);

    ListRuleRepository listRuleRepository = ListRuleRepository(&csvService, init.getListRulesFilePath());
    ListRuleService listRuleService = ListRuleService(ioService, listRuleRepository, listService, configService);
    listRuleService.subscribeToEvents(bus);
    ListRuleContext listRuleContext = ListRuleContext::fromEnvironment(init.getHomeDir());

    // ----
    // Determine the list the command works on: --list, then the list rules, then the list in use
    ListName currentList = CurrentList(configService, listRuleService, listRuleContext).determine(command);

    // ----
    // Dealing with command autocomplete
    if (CommandService::isCommand(command, Command::COMMAND_AUTOCOMPLETE)) {
        try {
            CommandAutoCompleteUseCase(ioService, commandService, listService, listItemService, listRuleService)
                .execute(command, currentList);
            return 0;
        } catch (const std::exception& e) {
            // Just Quit
            return 1;
        }
    }

    // ----
    // TEMPORARY: rows now carry a parent_id column, refuse to run on unmigrated data
    // (checked first: unmigrated rows can't be read, so the id check below would be wrong)
    if (listItemService.hasLegacyRowLayout(currentList)) {
        ioService.br();
        ioService.error("Your lists still use the old row layout (no parent_id column).");
        ioService.info("Run once, from the todoos repository:  scripts/migrate-parent-id.py");
        ioService.message("(add --dry-run first to preview; with a synced setup, migrate on one machine and let it "
                          "sync before upgrading the others)");
        ioService.br();
        return 1;
    }

    // ----
    // TEMPORARY: rows now carry a type column, refuse to run on unmigrated data
    // (checked before the id check below: rows without the column can't be read)
    if (listItemService.hasRowsWithoutType(currentList)) {
        ioService.br();
        ioService.error("Your lists still use the old row layout (no type column).");
        ioService.info("Run once, from the todoos repository:  scripts/migrate-type.py");
        ioService.message("(add --dry-run first to preview; with a synced setup, migrate on one machine and let it "
                          "sync before upgrading the others)");
        ioService.br();
        return 1;
    }

    // ----
    // TEMPORARY: archived / deleted items now use 5-char ids, refuse to run on unmigrated data
    if (listItemService.hasLegacyVariantIds(currentList)) {
        ioService.br();
        ioService.error("Your archived/deleted items still use the old 4-char ids.");
        ioService.info("Run once, from the todoos repository:  scripts/migrate-archive-ids.py");
        ioService.message("(add --dry-run first to preview; with a synced setup, migrate on one machine and let it "
                          "sync before upgrading the others)");
        ioService.br();
        return 1;
    }

    // ----
    // Initializing cli actions and frontend
    ThemeService themeService = ThemeService(ioService, configService, listService, listItemService);
    CommandRouter commandRouter = CommandRouter(ioService,
                                                help,
                                                commandService,
                                                configService,
                                                fileStorageService,
                                                listService,
                                                listItemService,
                                                themeService,
                                                descriptionRepository,
                                                descriptionService,
                                                listRuleService,
                                                listRuleContext);

    // ----
    // Do the actions and print
    try {
        commandRouter.execute(command, currentList);
    } catch (ListNotFoundException& e) {
        help.listNotFound(e.getName());
        return 1;
    } catch (ListItemNotFoundException& e) {
        help.listItemNotFound(e.getId(), e.getListName());
        return 1;
    } catch (std::exception& e) {
        help.commandNotFound();
        return 1;
    }

    // ----
    // Keep the program opens until a button is pressed
    if (command.hasOption("no-quit")) {
        ioService.br();
        ioService.ask("Press any key to quit");
    }

    // 0 on success; 1 when the command printed an error, so that `todoos … && …` stops on failures
    return ioService.hasPrintedError() ? 1 : 0;
}
