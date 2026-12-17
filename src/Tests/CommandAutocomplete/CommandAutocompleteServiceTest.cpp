#include "../../FileDataStorageRepositories/DescriptionRepository.h"
#include "../../FileDataStorageRepositories/ListItemRepository.h"
#include "../../FileDataStorageRepositories/ListRuleRepository.h"
#include "../../IOService/IOService.h"
#include "../../List/CurrentList.h"
#include "../../List/ListItemService.h"
#include "../../List/Rules/ListRuleService.h"
#include "../../Serializers/ConfSerializer.h"
#include "../../Serializers/CsvSerializer.h"
#include "../../Serializers/JsonSerializer.h"
#include "../../UseCase/CommandAutoCompleteUseCase.h"
#include "../Mock/MockAppInitialization.h"
#include "../Mock/MockAppInstallation.h"
#include <catch2/catch_test_macros.hpp>
#include <iostream>

std::string
captureGetCompletionOutput(CommandAutoCompleteUseCase& autocompleteService, Command& command, ListName& currentList)
{
    std::ostringstream oss;
    std::streambuf* coutBuffer = std::cout.rdbuf();
    std::cout.rdbuf(oss.rdbuf());

    // Call execute()
    autocompleteService.execute(command, currentList);

    // Restore cout buffer
    std::cout.rdbuf(coutBuffer);

    // Get the printed output
    return oss.str();
}

TEST_CASE("CommandAutocompleteService Tests", "[CommandAutocompleteService]")
{
    // Create mock objects
    std::string channel = "cli";
    IOService ioService(channel);
    ConfSerializer confService = ConfSerializer(ioService);
    JsonSerializer jsonService = JsonSerializer(ioService);
    CsvSerializer ruleSerializer(ioService);
    std::unique_ptr<DataSerializerInterface> fileDataStorageServicePtr = std::make_unique<JsonSerializer>(ioService);
    std::unique_ptr<DataSerializerInterface> fileDataConfigStorageServicePtr =
        std::make_unique<ConfSerializer>(ioService);
    MockAppInitialization init(ioService, "_todoos_CommandAutocompleteServiceTest");
    MockAppInstallation installation(ioService, jsonService, confService, init);
    std::string tempListName = "tempListName";
    std::string tempList2Name = "tempList2Name";
    installation.make();
    EventBus bus = EventBus();
    CommandRegistry commandList;
    CommandShortcut commandShortcutService = CommandShortcut();
    CommandOption commandOption = CommandOption();
    auto commandService = CommandService(commandList, commandOption);

    SECTION("Autocomplete commands: commands")
    {
        Command command = Command("__complete", {}, {}, "__complete");

        ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
        ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        PriorityService priorityService = PriorityService();
        StatusService statusService = StatusService();
        ListItemRepository listItemRepository(
            configService, fileDataStorageServicePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, fileDataStorageServicePtr.get());
        ListService listService(ioService, configService, listRepository, bus);

        // Create an instance of CommandAutocompleteService
        ListRuleRepository listRuleRepository(&ruleSerializer, init.getListRulesFilePath());
        ListRuleService listRuleService(ioService, listRuleRepository, listService, configService);
        CommandAutoCompleteUseCase autocompleteService(
            ioService, commandService, listService, listItemService, listRuleService);
        ListName currentList = CurrentList(configService).determine(command);

        // Test getCompletion function
        REQUIRE_NOTHROW(autocompleteService.execute(command, currentList));

        // Capture the printed output of getCompletion()
        std::string printedString = captureGetCompletionOutput(autocompleteService, command, currentList);
        std::string expectedString = commandService.getMainCommandListAsString() + "\n";
        REQUIRE(printedString == expectedString);
    }

    SECTION("Autocomplete commands: __complete show")
    {
        Command command = Command("__complete", { "show" }, {}, "__complete show");

        ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
        ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        PriorityService priorityService = PriorityService();
        StatusService statusService = StatusService();
        ListItemRepository listItemRepository(
            configService, fileDataStorageServicePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, fileDataStorageServicePtr.get());
        ListService listService(ioService, configService, listRepository, bus);

        // Create an instance of CommandAutocompleteService
        ListRuleRepository listRuleRepository(&ruleSerializer, init.getListRulesFilePath());
        ListRuleService listRuleService(ioService, listRuleRepository, listService, configService);
        CommandAutoCompleteUseCase autocompleteService(
            ioService, commandService, listService, listItemService, listRuleService);
        ListName currentList = CurrentList(configService).determine(command);

        // Test getCompletion function
        REQUIRE_NOTHROW(autocompleteService.execute(command, currentList));

        // Capture the printed output of getCompletion()
        std::string printedString = captureGetCompletionOutput(autocompleteService, command, currentList);
        std::string expectedString = "tempList2Name tempListName\n";
        REQUIRE(printedString == expectedString);
    }

    SECTION("Autocomplete commands: __complete show tempListName")
    {
        Command command = Command("__complete", { "show", "tempListName" }, {}, "__complete show tempListName");

        ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
        ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        PriorityService priorityService = PriorityService();
        StatusService statusService = StatusService();
        ListItemRepository listItemRepository(
            configService, fileDataStorageServicePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, fileDataStorageServicePtr.get());
        ListService listService(ioService, configService, listRepository, bus);

        // Create an instance of CommandAutocompleteService
        ListRuleRepository listRuleRepository(&ruleSerializer, init.getListRulesFilePath());
        ListRuleService listRuleService(ioService, listRuleRepository, listService, configService);
        CommandAutoCompleteUseCase autocompleteService(
            ioService, commandService, listService, listItemService, listRuleService);
        ListName currentList = CurrentList(configService).determine(command);

        // Test getCompletion function
        REQUIRE_NOTHROW(autocompleteService.execute(command, currentList));

        // Capture the printed output of getCompletion()
        std::string printedString = captureGetCompletionOutput(autocompleteService, command, currentList);
        std::string expectedString = "tempList2Name tempListName\n";
        REQUIRE(printedString == expectedString);
    }

    SECTION("Autocomplete commands: __complete add")
    {
        Command command = Command("__complete", { "add" }, {}, "__complete add");

        ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
        ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        PriorityService priorityService = PriorityService();
        StatusService statusService = StatusService();
        ListItemRepository listItemRepository(
            configService, fileDataStorageServicePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, fileDataStorageServicePtr.get());
        ListService listService(ioService, configService, listRepository, bus);

        // Create an instance of CommandAutocompleteService
        ListRuleRepository listRuleRepository(&ruleSerializer, init.getListRulesFilePath());
        ListRuleService listRuleService(ioService, listRuleRepository, listService, configService);
        CommandAutoCompleteUseCase autocompleteService(
            ioService, commandService, listService, listItemService, listRuleService);
        ListName currentList = CurrentList(configService).determine(command);

        // Test getCompletion function
        REQUIRE_NOTHROW(autocompleteService.execute(command, currentList));

        // Capture the printed output of getCompletion()
        std::string printedString = captureGetCompletionOutput(autocompleteService, command, currentList);
        std::string expectedString = "";
        REQUIRE(printedString == expectedString);
    }

    SECTION("Autocomplete commands: __complete add -p urg")
    {
        Command command = Command("__complete", { "add" }, { { "priority", "urg" } }, "__complete add -p urg");

        ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
        ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        PriorityService priorityService = PriorityService();
        StatusService statusService = StatusService();
        ListItemRepository listItemRepository(
            configService, fileDataStorageServicePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, fileDataStorageServicePtr.get());
        ListService listService(ioService, configService, listRepository, bus);

        // Create an instance of CommandAutocompleteService
        ListRuleRepository listRuleRepository(&ruleSerializer, init.getListRulesFilePath());
        ListRuleService listRuleService(ioService, listRuleRepository, listService, configService);
        CommandAutoCompleteUseCase autocompleteService(
            ioService, commandService, listService, listItemService, listRuleService);
        ListName currentList = CurrentList(configService).determine(command);

        // Test getCompletion function
        REQUIRE_NOTHROW(autocompleteService.execute(command, currentList));

        // Capture the printed output of getCompletion()
        std::string printedString = captureGetCompletionOutput(autocompleteService, command, currentList);
        std::string expectedString = priorityService.getNamesAsString() + "\n";
        REQUIRE(printedString == expectedString);
    }

    SECTION("Autocomplete commands: __complete add -p major")
    {
        Command command = Command("__complete", { "add" }, { { "priority", "major" } }, "__complete add -p major");

        ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
        ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        PriorityService priorityService = PriorityService();
        StatusService statusService = StatusService();
        ListItemRepository listItemRepository(
            configService, fileDataStorageServicePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, fileDataStorageServicePtr.get());
        ListService listService(ioService, configService, listRepository, bus);

        // Create an instance of CommandAutocompleteService
        ListRuleRepository listRuleRepository(&ruleSerializer, init.getListRulesFilePath());
        ListRuleService listRuleService(ioService, listRuleRepository, listService, configService);
        CommandAutoCompleteUseCase autocompleteService(
            ioService, commandService, listService, listItemService, listRuleService);
        ListName currentList = CurrentList(configService).determine(command);

        // Test getCompletion function
        REQUIRE_NOTHROW(autocompleteService.execute(command, currentList));

        // Capture the printed output of getCompletion()
        std::string printedString = captureGetCompletionOutput(autocompleteService, command, currentList);
        std::string expectedString = "";
        REQUIRE(printedString == expectedString);
    }

    SECTION("Autocomplete commands: __complete add -s")
    {
        Command command = Command("__complete", { "add" }, { { "status", "" } }, "__complete add -s");

        ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
        ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        PriorityService priorityService = PriorityService();
        StatusService statusService = StatusService();
        ListItemRepository listItemRepository(
            configService, fileDataStorageServicePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, fileDataStorageServicePtr.get());
        ListService listService(ioService, configService, listRepository, bus);

        // Create an instance of CommandAutocompleteService
        ListRuleRepository listRuleRepository(&ruleSerializer, init.getListRulesFilePath());
        ListRuleService listRuleService(ioService, listRuleRepository, listService, configService);
        CommandAutoCompleteUseCase autocompleteService(
            ioService, commandService, listService, listItemService, listRuleService);
        ListName currentList = CurrentList(configService).determine(command);

        // Test getCompletion function
        REQUIRE_NOTHROW(autocompleteService.execute(command, currentList));

        // Capture the printed output of getCompletion()
        std::string printedString = captureGetCompletionOutput(autocompleteService, command, currentList);
        std::string expectedString = statusService.getCommandNamesAsString() + "\n";
        REQUIRE(printedString == expectedString);
    }

    SECTION("Autocomplete commands: __complete add -s to-")
    {
        Command command = Command("__complete", { "add" }, { { "status", "to-" } }, "__complete add -s to-");

        ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
        ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        PriorityService priorityService = PriorityService();
        StatusService statusService = StatusService();
        ListItemRepository listItemRepository(
            configService, fileDataStorageServicePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, fileDataStorageServicePtr.get());
        ListService listService(ioService, configService, listRepository, bus);

        // Create an instance of CommandAutocompleteService
        ListRuleRepository listRuleRepository(&ruleSerializer, init.getListRulesFilePath());
        ListRuleService listRuleService(ioService, listRuleRepository, listService, configService);
        CommandAutoCompleteUseCase autocompleteService(
            ioService, commandService, listService, listItemService, listRuleService);
        ListName currentList = CurrentList(configService).determine(command);

        // Test getCompletion function
        REQUIRE_NOTHROW(autocompleteService.execute(command, currentList));

        // Capture the printed output of getCompletion()
        std::string printedString = captureGetCompletionOutput(autocompleteService, command, currentList);
        std::string expectedString = statusService.getCommandNamesAsString() + "\n";
        REQUIRE(printedString == expectedString);
    }

    SECTION("Autocomplete commands: __complete add -s to-do")
    {
        Command command = Command("__complete", { "add" }, { { "status", "queued" } }, "__complete add -s to-do");

        ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
        ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        PriorityService priorityService = PriorityService();
        StatusService statusService = StatusService();
        ListItemRepository listItemRepository(
            configService, fileDataStorageServicePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, fileDataStorageServicePtr.get());
        ListService listService(ioService, configService, listRepository, bus);

        // Create an instance of CommandAutocompleteService
        ListRuleRepository listRuleRepository(&ruleSerializer, init.getListRulesFilePath());
        ListRuleService listRuleService(ioService, listRuleRepository, listService, configService);
        CommandAutoCompleteUseCase autocompleteService(
            ioService, commandService, listService, listItemService, listRuleService);
        ListName currentList = CurrentList(configService).determine(command);

        // Test getCompletion function
        REQUIRE_NOTHROW(autocompleteService.execute(command, currentList));

        // Capture the printed output of getCompletion()
        std::string printedString = captureGetCompletionOutput(autocompleteService, command, currentList);
        std::string expectedString = "";
        REQUIRE(printedString == expectedString);
    }

    SECTION("Autocomplete commands: __complete add ceci est un test")
    {
        Command command =
            Command("__complete", { "add", "ceci", "est", "un", "test" }, {}, "__complete add ceci est un test");

        ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
        ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        PriorityService priorityService = PriorityService();
        StatusService statusService = StatusService();
        ListItemRepository listItemRepository(
            configService, fileDataStorageServicePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, fileDataStorageServicePtr.get());
        ListService listService(ioService, configService, listRepository, bus);

        // Create an instance of CommandAutocompleteService
        ListRuleRepository listRuleRepository(&ruleSerializer, init.getListRulesFilePath());
        ListRuleService listRuleService(ioService, listRuleRepository, listService, configService);
        CommandAutoCompleteUseCase autocompleteService(
            ioService, commandService, listService, listItemService, listRuleService);
        ListName currentList = CurrentList(configService).determine(command);

        // Test getCompletion function
        REQUIRE_NOTHROW(autocompleteService.execute(command, currentList));

        // Capture the printed output of getCompletion()
        std::string printedString = captureGetCompletionOutput(autocompleteService, command, currentList);
        std::string expectedString = "";
        REQUIRE(printedString == expectedString);
    }

    SECTION("Autocomplete commands: __complete add with list")
    {
        Command command =
            Command("__complete", { "add" }, { { "list", "tempListName" } }, "__complete -l tempListName add");

        ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
        ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        PriorityService priorityService = PriorityService();
        StatusService statusService = StatusService();
        ListItemRepository listItemRepository(
            configService, fileDataStorageServicePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, fileDataStorageServicePtr.get());
        ListService listService(ioService, configService, listRepository, bus);

        // Create an instance of CommandAutocompleteService
        ListRuleRepository listRuleRepository(&ruleSerializer, init.getListRulesFilePath());
        ListRuleService listRuleService(ioService, listRuleRepository, listService, configService);
        CommandAutoCompleteUseCase autocompleteService(
            ioService, commandService, listService, listItemService, listRuleService);
        ListName currentList = CurrentList(configService).determine(command);

        // Test getCompletion function
        REQUIRE_NOTHROW(autocompleteService.execute(command, currentList));

        // Capture the printed output of getCompletion()
        std::string printedString = captureGetCompletionOutput(autocompleteService, command, currentList);
        std::string expectedString = "";
        REQUIRE(printedString == expectedString);
    }

    SECTION("Autocomplete commands: __complete add with list and priority")
    {
        Command command = Command("__complete",
                                  { "add" },
                                  { { "list", "tempListName" }, { "priority", "normal" } },
                                  "__complete -l tempListName -p normal add");

        ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
        ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        PriorityService priorityService = PriorityService();
        StatusService statusService = StatusService();
        ListItemRepository listItemRepository(
            configService, fileDataStorageServicePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, fileDataStorageServicePtr.get());
        ListService listService(ioService, configService, listRepository, bus);

        // Create an instance of CommandAutocompleteService
        ListRuleRepository listRuleRepository(&ruleSerializer, init.getListRulesFilePath());
        ListRuleService listRuleService(ioService, listRuleRepository, listService, configService);
        CommandAutoCompleteUseCase autocompleteService(
            ioService, commandService, listService, listItemService, listRuleService);
        ListName currentList = CurrentList(configService).determine(command);

        // Test getCompletion function
        REQUIRE_NOTHROW(autocompleteService.execute(command, currentList));

        // Capture the printed output of getCompletion()
        std::string printedString = captureGetCompletionOutput(autocompleteService, command, currentList);
        std::string expectedString = "";
        REQUIRE(printedString == expectedString);
    }

    SECTION("Autocomplete commands: __complete -l tempListName")
    {
        Command command = Command("__complete", {}, { { "list", "tempListName" } }, "__complete -l tempListName");

        ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
        ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        PriorityService priorityService = PriorityService();
        StatusService statusService = StatusService();
        ListItemRepository listItemRepository(
            configService, fileDataStorageServicePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, fileDataStorageServicePtr.get());
        ListService listService(ioService, configService, listRepository, bus);

        // Create an instance of CommandAutocompleteService
        ListRuleRepository listRuleRepository(&ruleSerializer, init.getListRulesFilePath());
        ListRuleService listRuleService(ioService, listRuleRepository, listService, configService);
        CommandAutoCompleteUseCase autocompleteService(
            ioService, commandService, listService, listItemService, listRuleService);
        ListName currentList = CurrentList(configService).determine(command);

        // Test getCompletion function
        REQUIRE_NOTHROW(autocompleteService.execute(command, currentList));

        // Capture the printed output of getCompletion()
        std::string printedString = captureGetCompletionOutput(autocompleteService, command, currentList);
        std::string expectedString = commandService.getMainCommandListAsString() + "\n";
        REQUIRE(printedString == expectedString);
    }

    SECTION("Autocomplete commands: __complete add -l test2")
    {
        Command command = Command("__complete", { "add" }, { { "list", "test2" } }, "__complete add -l test2");

        ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
        ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        PriorityService priorityService = PriorityService();
        StatusService statusService = StatusService();
        ListItemRepository listItemRepository(
            configService, fileDataStorageServicePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, fileDataStorageServicePtr.get());
        ListService listService(ioService, configService, listRepository, bus);

        // Create an instance of CommandAutocompleteService
        ListRuleRepository listRuleRepository(&ruleSerializer, init.getListRulesFilePath());
        ListRuleService listRuleService(ioService, listRuleRepository, listService, configService);
        CommandAutoCompleteUseCase autocompleteService(
            ioService, commandService, listService, listItemService, listRuleService);
        ListName currentList = CurrentList(configService).determine(command);

        // Test getCompletion function
        REQUIRE_NOTHROW(autocompleteService.execute(command, currentList));

        // Capture the printed output of getCompletion()
        std::string printedString = captureGetCompletionOutput(autocompleteService, command, currentList);
        std::string expectedString = "tempList2Name tempListName\n";
        REQUIRE(printedString == expectedString);
    }

    SECTION("Autocomplete commands: __complete add -l wrongList")
    {
        Command command = Command("__complete", { "add" }, { { "list", "wrongList" } }, "__complete -l wrongList add");

        ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
        ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        PriorityService priorityService = PriorityService();
        StatusService statusService = StatusService();
        ListItemRepository listItemRepository(
            configService, fileDataStorageServicePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, fileDataStorageServicePtr.get());
        ListService listService(ioService, configService, listRepository, bus);

        // Create an instance of CommandAutocompleteService
        ListRuleRepository listRuleRepository(&ruleSerializer, init.getListRulesFilePath());
        ListRuleService listRuleService(ioService, listRuleRepository, listService, configService);
        CommandAutoCompleteUseCase autocompleteService(
            ioService, commandService, listService, listItemService, listRuleService);
        ListName currentList = CurrentList(configService).determine(command);

        // Test getCompletion function
        REQUIRE_NOTHROW(autocompleteService.execute(command, currentList));

        // Capture the printed output of getCompletion()
        std::string printedString = captureGetCompletionOutput(autocompleteService, command, currentList);
        std::string expectedString = "tempList2Name tempListName\n";
        REQUIRE(printedString == expectedString);
    }

    SECTION("Autocomplete commands: __complete edit")
    {
        Command command = Command("__complete", { "edit" }, {}, "__complete edit");

        ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
        ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        PriorityService priorityService = PriorityService();
        StatusService statusService = StatusService();
        ListItemRepository listItemRepository(
            configService, fileDataStorageServicePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, fileDataStorageServicePtr.get());
        ListService listService(ioService, configService, listRepository, bus);

        // Create an instance of CommandAutocompleteService
        ListRuleRepository listRuleRepository(&ruleSerializer, init.getListRulesFilePath());
        ListRuleService listRuleService(ioService, listRuleRepository, listService, configService);
        CommandAutoCompleteUseCase autocompleteService(
            ioService, commandService, listService, listItemService, listRuleService);
        ListName currentList = CurrentList(configService).determine(command);

        // Test getCompletion function
        REQUIRE_NOTHROW(autocompleteService.execute(command, currentList));

        // Capture the printed output of getCompletion()
        std::string printedString = captureGetCompletionOutput(autocompleteService, command, currentList);
        std::string expectedString = "aaaa bbbb\n";
        REQUIRE(printedString == expectedString);
    }

    SECTION("Autocomplete commands: __complete edit aaaa")
    {
        Command command = Command("__complete", { "edit", "aaaa" }, {}, "__complete edit aaaa");

        ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
        ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        PriorityService priorityService = PriorityService();
        StatusService statusService = StatusService();
        ListItemRepository listItemRepository(
            configService, fileDataStorageServicePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, fileDataStorageServicePtr.get());
        ListService listService(ioService, configService, listRepository, bus);

        // Create an instance of CommandAutocompleteService
        ListRuleRepository listRuleRepository(&ruleSerializer, init.getListRulesFilePath());
        ListRuleService listRuleService(ioService, listRuleRepository, listService, configService);
        CommandAutoCompleteUseCase autocompleteService(
            ioService, commandService, listService, listItemService, listRuleService);
        ListName currentList = CurrentList(configService).determine(command);

        // Test getCompletion function
        REQUIRE_NOTHROW(autocompleteService.execute(command, currentList));

        // Capture the printed output of getCompletion()
        std::string printedString = captureGetCompletionOutput(autocompleteService, command, currentList);
        std::string expectedString = "\"test\\ 1\"\n";
        REQUIRE(printedString == expectedString);
    }

    SECTION("Autocomplete commands: __complete edit aaaa test")
    {
        Command command = Command("__complete", { "edit", "aaaa", "test" }, {}, "__complete edit aaaa test");

        ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
        ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        PriorityService priorityService = PriorityService();
        StatusService statusService = StatusService();
        ListItemRepository listItemRepository(
            configService, fileDataStorageServicePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, fileDataStorageServicePtr.get());
        ListService listService(ioService, configService, listRepository, bus);

        // Create an instance of CommandAutocompleteService
        ListRuleRepository listRuleRepository(&ruleSerializer, init.getListRulesFilePath());
        ListRuleService listRuleService(ioService, listRuleRepository, listService, configService);
        CommandAutoCompleteUseCase autocompleteService(
            ioService, commandService, listService, listItemService, listRuleService);
        ListName currentList = CurrentList(configService).determine(command);

        // Test getCompletion function
        REQUIRE_NOTHROW(autocompleteService.execute(command, currentList));

        // Capture the printed output of getCompletion()
        std::string printedString = captureGetCompletionOutput(autocompleteService, command, currentList);
        std::string expectedString = "";
        REQUIRE(printedString == expectedString);
    }

    SECTION("Autocomplete commands: __complete wrong")
    {
        Command command = Command("__complete", { "wrong" }, {}, "__complete wrong");

        ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
        ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        PriorityService priorityService = PriorityService();
        StatusService statusService = StatusService();
        ListItemRepository listItemRepository(
            configService, fileDataStorageServicePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, fileDataStorageServicePtr.get());
        ListService listService(ioService, configService, listRepository, bus);

        // Create an instance of CommandAutocompleteService
        ListRuleRepository listRuleRepository(&ruleSerializer, init.getListRulesFilePath());
        ListRuleService listRuleService(ioService, listRuleRepository, listService, configService);
        CommandAutoCompleteUseCase autocompleteService(
            ioService, commandService, listService, listItemService, listRuleService);
        ListName currentList = CurrentList(configService).determine(command);

        // Test getCompletion function
        REQUIRE_NOTHROW(autocompleteService.execute(command, currentList));

        // Capture the printed output of getCompletion()
        std::string printedString = captureGetCompletionOutput(autocompleteService, command, currentList);
        std::string expectedString = "";
        REQUIRE(printedString == expectedString);
    }

    SECTION("Autocomplete commands: __complete com")
    {
        Command command = Command("__complete", { "com" }, {}, "__complete com");

        ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
        ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        PriorityService priorityService = PriorityService();
        StatusService statusService = StatusService();
        ListItemRepository listItemRepository(
            configService, fileDataStorageServicePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, fileDataStorageServicePtr.get());
        ListService listService(ioService, configService, listRepository, bus);

        // Create an instance of CommandAutocompleteService
        ListRuleRepository listRuleRepository(&ruleSerializer, init.getListRulesFilePath());
        ListRuleService listRuleService(ioService, listRuleRepository, listService, configService);
        CommandAutoCompleteUseCase autocompleteService(
            ioService, commandService, listService, listItemService, listRuleService);
        ListName currentList = CurrentList(configService).determine(command);

        // Test getCompletion function
        REQUIRE_NOTHROW(autocompleteService.execute(command, currentList));

        // Capture the printed output of getCompletion()
        std::string printedString = captureGetCompletionOutput(autocompleteService, command, currentList);
        std::string expectedString = commandService.getMainCommandListAsString() + "\n";
        REQUIRE(printedString == expectedString);
    }

    SECTION("Autocomplete commands: __complete -l tempListName com")
    {
        Command command =
            Command("__complete", { "com" }, { { "list", "tempListName" } }, "__complete -l tempListName com");

        ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
        ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        PriorityService priorityService = PriorityService();
        StatusService statusService = StatusService();
        ListItemRepository listItemRepository(
            configService, fileDataStorageServicePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, fileDataStorageServicePtr.get());
        ListService listService(ioService, configService, listRepository, bus);

        // Create an instance of CommandAutocompleteService
        ListRuleRepository listRuleRepository(&ruleSerializer, init.getListRulesFilePath());
        ListRuleService listRuleService(ioService, listRuleRepository, listService, configService);
        CommandAutoCompleteUseCase autocompleteService(
            ioService, commandService, listService, listItemService, listRuleService);
        ListName currentList = CurrentList(configService).determine(command);

        // Test getCompletion function
        REQUIRE_NOTHROW(autocompleteService.execute(command, currentList));

        // Capture the printed output of getCompletion()
        std::string printedString = captureGetCompletionOutput(autocompleteService, command, currentList);
        std::string expectedString = commandService.getMainCommandListAsString() + "\n";
        REQUIRE(printedString == expectedString);
    }

    SECTION("Autocomplete commands: __complete -l")
    {
        Command command = Command("__complete", {}, { { "list", "" } }, "__complete -l");

        ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
        ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        PriorityService priorityService = PriorityService();
        StatusService statusService = StatusService();
        ListItemRepository listItemRepository(
            configService, fileDataStorageServicePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, fileDataStorageServicePtr.get());
        ListService listService(ioService, configService, listRepository, bus);

        // Create an instance of CommandAutocompleteService
        ListRuleRepository listRuleRepository(&ruleSerializer, init.getListRulesFilePath());
        ListRuleService listRuleService(ioService, listRuleRepository, listService, configService);
        CommandAutoCompleteUseCase autocompleteService(
            ioService, commandService, listService, listItemService, listRuleService);
        ListName currentList = CurrentList(configService).determine(command);

        // Test getCompletion function
        REQUIRE_NOTHROW(autocompleteService.execute(command, currentList));

        // Capture the printed output of getCompletion()
        std::string printedString = captureGetCompletionOutput(autocompleteService, command, currentList);
        std::string expectedString = "tempList2Name tempListName\n";
        REQUIRE(printedString == expectedString);
    }

    SECTION("Autocomplete commands: __complete print")
    {
        Command command = Command("__complete", { "print" }, {}, "__complete print");

        ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
        ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        PriorityService priorityService = PriorityService();
        StatusService statusService = StatusService();
        ListItemRepository listItemRepository(
            configService, fileDataStorageServicePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, fileDataStorageServicePtr.get());
        ListService listService(ioService, configService, listRepository, bus);

        // Create an instance of CommandAutocompleteService
        ListRuleRepository listRuleRepository(&ruleSerializer, init.getListRulesFilePath());
        ListRuleService listRuleService(ioService, listRuleRepository, listService, configService);
        CommandAutoCompleteUseCase autocompleteService(
            ioService, commandService, listService, listItemService, listRuleService);
        ListName currentList = CurrentList(configService).determine(command);

        // Test getCompletion function
        REQUIRE_NOTHROW(autocompleteService.execute(command, currentList));

        // Capture the printed output of getCompletion()
        std::string printedString = captureGetCompletionOutput(autocompleteService, command, currentList);
        std::string expectedString = "";
        REQUIRE(printedString == expectedString);
    }

    SECTION("Autocomplete commands: __complete list")
    {
        Command command = Command("__complete", { "list" }, {}, "__complete list");

        ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
        ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        PriorityService priorityService = PriorityService();
        StatusService statusService = StatusService();
        ListItemRepository listItemRepository(
            configService, fileDataStorageServicePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, fileDataStorageServicePtr.get());
        ListService listService(ioService, configService, listRepository, bus);

        // Create an instance of CommandAutocompleteService
        ListRuleRepository listRuleRepository(&ruleSerializer, init.getListRulesFilePath());
        ListRuleService listRuleService(ioService, listRuleRepository, listService, configService);
        CommandAutoCompleteUseCase autocompleteService(
            ioService, commandService, listService, listItemService, listRuleService);
        ListName currentList = CurrentList(configService).determine(command);

        // Test getCompletion function
        REQUIRE_NOTHROW(autocompleteService.execute(command, currentList));

        // Capture the printed output of getCompletion()
        std::string printedString = captureGetCompletionOutput(autocompleteService, command, currentList);
        std::string expectedString = "add rename remove show copy rules\n";
        REQUIRE(printedString == expectedString);
    }

    SECTION("Autocomplete commands: __complete list add")
    {
        Command command = Command("__complete", { "list", "add" }, {}, "__complete list add");

        ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
        ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        PriorityService priorityService = PriorityService();
        StatusService statusService = StatusService();
        ListItemRepository listItemRepository(
            configService, fileDataStorageServicePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, fileDataStorageServicePtr.get());
        ListService listService(ioService, configService, listRepository, bus);

        // Create an instance of CommandAutocompleteService
        ListRuleRepository listRuleRepository(&ruleSerializer, init.getListRulesFilePath());
        ListRuleService listRuleService(ioService, listRuleRepository, listService, configService);
        CommandAutoCompleteUseCase autocompleteService(
            ioService, commandService, listService, listItemService, listRuleService);
        ListName currentList = CurrentList(configService).determine(command);

        // Test getCompletion function
        REQUIRE_NOTHROW(autocompleteService.execute(command, currentList));

        // Capture the printed output of getCompletion()
        std::string printedString = captureGetCompletionOutput(autocompleteService, command, currentList);
        std::string expectedString = "";
        REQUIRE(printedString == expectedString);
    }

    SECTION("Autocomplete commands: __complete list rename")
    {
        Command command = Command("__complete", { "list", "rename" }, {}, "__complete list rename");

        ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
        ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        PriorityService priorityService = PriorityService();
        StatusService statusService = StatusService();
        ListItemRepository listItemRepository(
            configService, fileDataStorageServicePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, fileDataStorageServicePtr.get());
        ListService listService(ioService, configService, listRepository, bus);

        // Create an instance of CommandAutocompleteService
        ListRuleRepository listRuleRepository(&ruleSerializer, init.getListRulesFilePath());
        ListRuleService listRuleService(ioService, listRuleRepository, listService, configService);
        CommandAutoCompleteUseCase autocompleteService(
            ioService, commandService, listService, listItemService, listRuleService);
        ListName currentList = CurrentList(configService).determine(command);

        // Test getCompletion function
        REQUIRE_NOTHROW(autocompleteService.execute(command, currentList));

        // Capture the printed output of getCompletion()
        std::string printedString = captureGetCompletionOutput(autocompleteService, command, currentList);
        std::string expectedString = "tempList2Name tempListName\n";
        REQUIRE(printedString == expectedString);
    }

    SECTION("Autocomplete commands: __complete list rename tempListName")
    {
        Command command =
            Command("__complete", { "list", "rename", "tempListName" }, {}, "__complete list rename tempListName");

        ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
        ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        PriorityService priorityService = PriorityService();
        StatusService statusService = StatusService();
        ListItemRepository listItemRepository(
            configService, fileDataStorageServicePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, fileDataStorageServicePtr.get());
        ListService listService(ioService, configService, listRepository, bus);

        // Create an instance of CommandAutocompleteService
        ListRuleRepository listRuleRepository(&ruleSerializer, init.getListRulesFilePath());
        ListRuleService listRuleService(ioService, listRuleRepository, listService, configService);
        CommandAutoCompleteUseCase autocompleteService(
            ioService, commandService, listService, listItemService, listRuleService);
        ListName currentList = CurrentList(configService).determine(command);

        // Test getCompletion function
        REQUIRE_NOTHROW(autocompleteService.execute(command, currentList));

        // Capture the printed output of getCompletion()
        std::string printedString = captureGetCompletionOutput(autocompleteService, command, currentList);
        std::string expectedString = "";
        REQUIRE(printedString == expectedString);
    }

    SECTION("Autocomplete commands: __complete list rename tempListName -l tempList2Name")
    {
        Command command = Command("__complete",
                                  { "list", "rename", "tempListName" },
                                  { { "list", "tempList2Name" } },
                                  "__complete list rename tempListName -l tempList2Name");

        ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
        ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        PriorityService priorityService = PriorityService();
        StatusService statusService = StatusService();
        ListItemRepository listItemRepository(
            configService, fileDataStorageServicePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, fileDataStorageServicePtr.get());
        ListService listService(ioService, configService, listRepository, bus);

        // Create an instance of CommandAutocompleteService
        ListRuleRepository listRuleRepository(&ruleSerializer, init.getListRulesFilePath());
        ListRuleService listRuleService(ioService, listRuleRepository, listService, configService);
        CommandAutoCompleteUseCase autocompleteService(
            ioService, commandService, listService, listItemService, listRuleService);
        ListName currentList = CurrentList(configService).determine(command);

        // Test getCompletion function
        REQUIRE_NOTHROW(autocompleteService.execute(command, currentList));

        // Capture the printed output of getCompletion()
        std::string printedString = captureGetCompletionOutput(autocompleteService, command, currentList);
        std::string expectedString = "";
        REQUIRE(printedString == expectedString);
    }

    SECTION("Autocomplete commands: __complete list remove")
    {
        Command command = Command("__complete", { "list", "remove" }, {}, "__complete list remove");

        ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
        ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        PriorityService priorityService = PriorityService();
        StatusService statusService = StatusService();
        ListItemRepository listItemRepository(
            configService, fileDataStorageServicePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, fileDataStorageServicePtr.get());
        ListService listService(ioService, configService, listRepository, bus);

        // Create an instance of CommandAutocompleteService
        ListRuleRepository listRuleRepository(&ruleSerializer, init.getListRulesFilePath());
        ListRuleService listRuleService(ioService, listRuleRepository, listService, configService);
        CommandAutoCompleteUseCase autocompleteService(
            ioService, commandService, listService, listItemService, listRuleService);
        ListName currentList = CurrentList(configService).determine(command);

        // Test getCompletion function
        REQUIRE_NOTHROW(autocompleteService.execute(command, currentList));

        // Capture the printed output of getCompletion()
        std::string printedString = captureGetCompletionOutput(autocompleteService, command, currentList);
        std::string expectedString = "tempList2Name tempListName\n";
        REQUIRE(printedString == expectedString);
    }

    SECTION("Autocomplete commands: __complete list copy")
    {
        Command command = Command("__complete", { "list", "copy" }, {}, "__complete list copy");

        ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
        ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        PriorityService priorityService = PriorityService();
        StatusService statusService = StatusService();
        ListItemRepository listItemRepository(
            configService, fileDataStorageServicePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, fileDataStorageServicePtr.get());
        ListService listService(ioService, configService, listRepository, bus);

        // Create an instance of CommandAutocompleteService
        ListRuleRepository listRuleRepository(&ruleSerializer, init.getListRulesFilePath());
        ListRuleService listRuleService(ioService, listRuleRepository, listService, configService);
        CommandAutoCompleteUseCase autocompleteService(
            ioService, commandService, listService, listItemService, listRuleService);
        ListName currentList = CurrentList(configService).determine(command);

        // Test getCompletion function
        REQUIRE_NOTHROW(autocompleteService.execute(command, currentList));

        // Capture the printed output of getCompletion()
        std::string printedString = captureGetCompletionOutput(autocompleteService, command, currentList);
        std::string expectedString = "tempList2Name tempListName\n";
        REQUIRE(printedString == expectedString);
    }

    SECTION("Autocomplete commands: __complete list show")
    {
        Command command = Command("__complete", { "list", "show" }, {}, "__complete list show");

        ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
        ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        PriorityService priorityService = PriorityService();
        StatusService statusService = StatusService();
        ListItemRepository listItemRepository(
            configService, fileDataStorageServicePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, fileDataStorageServicePtr.get());
        ListService listService(ioService, configService, listRepository, bus);

        // Create an instance of CommandAutocompleteService
        ListRuleRepository listRuleRepository(&ruleSerializer, init.getListRulesFilePath());
        ListRuleService listRuleService(ioService, listRuleRepository, listService, configService);
        CommandAutoCompleteUseCase autocompleteService(
            ioService, commandService, listService, listItemService, listRuleService);
        ListName currentList = CurrentList(configService).determine(command);

        // Test getCompletion function
        REQUIRE_NOTHROW(autocompleteService.execute(command, currentList));

        // Capture the printed output of getCompletion()
        std::string printedString = captureGetCompletionOutput(autocompleteService, command, currentList);
        std::string expectedString = "";
        REQUIRE(printedString == expectedString);
    }

    SECTION("Autocomplete commands: __complete use")
    {
        Command command = Command("__complete", { "use" }, {}, "__complete use");

        ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
        ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        PriorityService priorityService = PriorityService();
        StatusService statusService = StatusService();
        ListItemRepository listItemRepository(
            configService, fileDataStorageServicePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, fileDataStorageServicePtr.get());
        ListService listService(ioService, configService, listRepository, bus);

        // Create an instance of CommandAutocompleteService
        ListRuleRepository listRuleRepository(&ruleSerializer, init.getListRulesFilePath());
        ListRuleService listRuleService(ioService, listRuleRepository, listService, configService);
        CommandAutoCompleteUseCase autocompleteService(
            ioService, commandService, listService, listItemService, listRuleService);
        ListName currentList = CurrentList(configService).determine(command);

        // Test getCompletion function
        REQUIRE_NOTHROW(autocompleteService.execute(command, currentList));

        // Capture the printed output of getCompletion()
        std::string printedString = captureGetCompletionOutput(autocompleteService, command, currentList);
        std::string expectedString = "tempList2Name tempListName\n";
        REQUIRE(printedString == expectedString);
    }

    SECTION("Autocomplete commands: __complete use tempListName")
    {
        Command command = Command("__complete", { "use", "tempListName" }, {}, "__complete use tempListName");

        ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
        ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        PriorityService priorityService = PriorityService();
        StatusService statusService = StatusService();
        ListItemRepository listItemRepository(
            configService, fileDataStorageServicePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, fileDataStorageServicePtr.get());
        ListService listService(ioService, configService, listRepository, bus);

        // Create an instance of CommandAutocompleteService
        ListRuleRepository listRuleRepository(&ruleSerializer, init.getListRulesFilePath());
        ListRuleService listRuleService(ioService, listRuleRepository, listService, configService);
        CommandAutoCompleteUseCase autocompleteService(
            ioService, commandService, listService, listItemService, listRuleService);
        ListName currentList = CurrentList(configService).determine(command);

        // Test getCompletion function
        REQUIRE_NOTHROW(autocompleteService.execute(command, currentList));

        // Capture the printed output of getCompletion()
        std::string printedString = captureGetCompletionOutput(autocompleteService, command, currentList);
        std::string expectedString = "";
        REQUIRE(printedString == expectedString);
    }

    SECTION("Autocomplete commands: __complete remove")
    {
        Command command = Command("__complete", { "remove" }, {}, "__complete remove");

        ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
        ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        PriorityService priorityService = PriorityService();
        StatusService statusService = StatusService();
        ListItemRepository listItemRepository(
            configService, fileDataStorageServicePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, fileDataStorageServicePtr.get());
        ListService listService(ioService, configService, listRepository, bus);

        // Create an instance of CommandAutocompleteService
        ListRuleRepository listRuleRepository(&ruleSerializer, init.getListRulesFilePath());
        ListRuleService listRuleService(ioService, listRuleRepository, listService, configService);
        CommandAutoCompleteUseCase autocompleteService(
            ioService, commandService, listService, listItemService, listRuleService);
        ListName currentList = CurrentList(configService).determine(command);

        // Test getCompletion function
        REQUIRE_NOTHROW(autocompleteService.execute(command, currentList));

        // Capture the printed output of getCompletion()
        std::string printedString = captureGetCompletionOutput(autocompleteService, command, currentList);
        std::string expectedString = "aaaa bbbb\n";
        REQUIRE(printedString == expectedString);
    }

    SECTION("Autocomplete commands: __complete remove aaaa")
    {
        Command command = Command("__complete", { "remove", "aaaa" }, {}, "__complete remove aaaa");

        ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
        ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        PriorityService priorityService = PriorityService();
        StatusService statusService = StatusService();
        ListItemRepository listItemRepository(
            configService, fileDataStorageServicePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, fileDataStorageServicePtr.get());
        ListService listService(ioService, configService, listRepository, bus);

        // Create an instance of CommandAutocompleteService
        ListRuleRepository listRuleRepository(&ruleSerializer, init.getListRulesFilePath());
        ListRuleService listRuleService(ioService, listRuleRepository, listService, configService);
        CommandAutoCompleteUseCase autocompleteService(
            ioService, commandService, listService, listItemService, listRuleService);
        ListName currentList = CurrentList(configService).determine(command);

        // Test getCompletion function
        REQUIRE_NOTHROW(autocompleteService.execute(command, currentList));

        // Capture the printed output of getCompletion()
        std::string printedString = captureGetCompletionOutput(autocompleteService, command, currentList);
        std::string expectedString = "aaaa bbbb\n";
        REQUIRE(printedString == expectedString);
    }

    SECTION("Autocomplete commands: __complete reset")
    {
        Command command = Command("__complete", { "reset" }, {}, "__complete reset");

        ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
        ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        PriorityService priorityService = PriorityService();
        StatusService statusService = StatusService();
        ListItemRepository listItemRepository(
            configService, fileDataStorageServicePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, fileDataStorageServicePtr.get());
        ListService listService(ioService, configService, listRepository, bus);

        // Create an instance of CommandAutocompleteService
        ListRuleRepository listRuleRepository(&ruleSerializer, init.getListRulesFilePath());
        ListRuleService listRuleService(ioService, listRuleRepository, listService, configService);
        CommandAutoCompleteUseCase autocompleteService(
            ioService, commandService, listService, listItemService, listRuleService);
        ListName currentList = CurrentList(configService).determine(command);

        // Test getCompletion function
        REQUIRE_NOTHROW(autocompleteService.execute(command, currentList));

        // Capture the printed output of getCompletion()
        std::string printedString = captureGetCompletionOutput(autocompleteService, command, currentList);
        std::string expectedString = "aaaa bbbb\n";
        REQUIRE(printedString == expectedString);
    }

    SECTION("Autocomplete commands: __complete reset aaaa")
    {
        Command command = Command("__complete", { "reset", "aaaa" }, {}, "__complete reset aaaa");

        ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
        ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        PriorityService priorityService = PriorityService();
        StatusService statusService = StatusService();
        ListItemRepository listItemRepository(
            configService, fileDataStorageServicePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, fileDataStorageServicePtr.get());
        ListService listService(ioService, configService, listRepository, bus);

        // Create an instance of CommandAutocompleteService
        ListRuleRepository listRuleRepository(&ruleSerializer, init.getListRulesFilePath());
        ListRuleService listRuleService(ioService, listRuleRepository, listService, configService);
        CommandAutoCompleteUseCase autocompleteService(
            ioService, commandService, listService, listItemService, listRuleService);
        ListName currentList = CurrentList(configService).determine(command);

        // Test getCompletion function
        REQUIRE_NOTHROW(autocompleteService.execute(command, currentList));

        // Capture the printed output of getCompletion()
        std::string printedString = captureGetCompletionOutput(autocompleteService, command, currentList);
        std::string expectedString = "aaaa bbbb\n";
        REQUIRE(printedString == expectedString);
    }

    SECTION("Autocomplete commands: __complete pause")
    {
        Command command = Command("__complete", { "pause" }, {}, "__complete pause");

        ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
        ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        PriorityService priorityService = PriorityService();
        StatusService statusService = StatusService();
        ListItemRepository listItemRepository(
            configService, fileDataStorageServicePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, fileDataStorageServicePtr.get());
        ListService listService(ioService, configService, listRepository, bus);

        // Create an instance of CommandAutocompleteService
        ListRuleRepository listRuleRepository(&ruleSerializer, init.getListRulesFilePath());
        ListRuleService listRuleService(ioService, listRuleRepository, listService, configService);
        CommandAutoCompleteUseCase autocompleteService(
            ioService, commandService, listService, listItemService, listRuleService);
        ListName currentList = CurrentList(configService).determine(command);

        // Test getCompletion function
        REQUIRE_NOTHROW(autocompleteService.execute(command, currentList));

        // Capture the printed output of getCompletion()
        std::string printedString = captureGetCompletionOutput(autocompleteService, command, currentList);
        std::string expectedString = "aaaa bbbb\n";
        REQUIRE(printedString == expectedString);
    }

    SECTION("Autocomplete commands: __complete pause aaaa")
    {
        Command command = Command("__complete", { "pause", "aaaa" }, {}, "__complete pause aaaa");

        ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
        ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        PriorityService priorityService = PriorityService();
        StatusService statusService = StatusService();
        ListItemRepository listItemRepository(
            configService, fileDataStorageServicePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, fileDataStorageServicePtr.get());
        ListService listService(ioService, configService, listRepository, bus);

        // Create an instance of CommandAutocompleteService
        ListRuleRepository listRuleRepository(&ruleSerializer, init.getListRulesFilePath());
        ListRuleService listRuleService(ioService, listRuleRepository, listService, configService);
        CommandAutoCompleteUseCase autocompleteService(
            ioService, commandService, listService, listItemService, listRuleService);
        ListName currentList = CurrentList(configService).determine(command);

        // Test getCompletion function
        REQUIRE_NOTHROW(autocompleteService.execute(command, currentList));

        // Capture the printed output of getCompletion()
        std::string printedString = captureGetCompletionOutput(autocompleteService, command, currentList);
        std::string expectedString = "aaaa bbbb\n";
        REQUIRE(printedString == expectedString);
    }

    SECTION("Autocomplete commands: __complete complete")
    {
        Command command = Command("__complete", { "complete" }, {}, "__complete complete");

        ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
        ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        PriorityService priorityService = PriorityService();
        StatusService statusService = StatusService();
        ListItemRepository listItemRepository(
            configService, fileDataStorageServicePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, fileDataStorageServicePtr.get());
        ListService listService(ioService, configService, listRepository, bus);

        // Create an instance of CommandAutocompleteService
        ListRuleRepository listRuleRepository(&ruleSerializer, init.getListRulesFilePath());
        ListRuleService listRuleService(ioService, listRuleRepository, listService, configService);
        CommandAutoCompleteUseCase autocompleteService(
            ioService, commandService, listService, listItemService, listRuleService);
        ListName currentList = CurrentList(configService).determine(command);

        // Test getCompletion function
        REQUIRE_NOTHROW(autocompleteService.execute(command, currentList));

        // Capture the printed output of getCompletion()
        std::string printedString = captureGetCompletionOutput(autocompleteService, command, currentList);
        std::string expectedString = "aaaa bbbb\n";
        REQUIRE(printedString == expectedString);
    }

    SECTION("Autocomplete commands: __complete complete aaaa")
    {
        Command command = Command("__complete", { "complete", "aaaa" }, {}, "__complete complete aaaa");

        ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
        ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        PriorityService priorityService = PriorityService();
        StatusService statusService = StatusService();
        ListItemRepository listItemRepository(
            configService, fileDataStorageServicePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, fileDataStorageServicePtr.get());
        ListService listService(ioService, configService, listRepository, bus);

        // Create an instance of CommandAutocompleteService
        ListRuleRepository listRuleRepository(&ruleSerializer, init.getListRulesFilePath());
        ListRuleService listRuleService(ioService, listRuleRepository, listService, configService);
        CommandAutoCompleteUseCase autocompleteService(
            ioService, commandService, listService, listItemService, listRuleService);
        ListName currentList = CurrentList(configService).determine(command);

        // Test getCompletion function
        REQUIRE_NOTHROW(autocompleteService.execute(command, currentList));

        // Capture the printed output of getCompletion()
        std::string printedString = captureGetCompletionOutput(autocompleteService, command, currentList);
        std::string expectedString = "aaaa bbbb\n";
        REQUIRE(printedString == expectedString);
    }

    SECTION("Autocomplete commands: __complete cancel")
    {
        Command command = Command("__complete", { "cancel" }, {}, "__complete cancel");

        ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
        ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        PriorityService priorityService = PriorityService();
        StatusService statusService = StatusService();
        ListItemRepository listItemRepository(
            configService, fileDataStorageServicePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, fileDataStorageServicePtr.get());
        ListService listService(ioService, configService, listRepository, bus);

        // Create an instance of CommandAutocompleteService
        ListRuleRepository listRuleRepository(&ruleSerializer, init.getListRulesFilePath());
        ListRuleService listRuleService(ioService, listRuleRepository, listService, configService);
        CommandAutoCompleteUseCase autocompleteService(
            ioService, commandService, listService, listItemService, listRuleService);
        ListName currentList = CurrentList(configService).determine(command);

        // Test getCompletion function
        REQUIRE_NOTHROW(autocompleteService.execute(command, currentList));

        // Capture the printed output of getCompletion()
        std::string printedString = captureGetCompletionOutput(autocompleteService, command, currentList);
        std::string expectedString = "aaaa bbbb\n";
        REQUIRE(printedString == expectedString);
    }

    SECTION("Autocomplete commands: __complete cancel aaaa")
    {
        Command command = Command("__complete", { "cancel", "aaaa" }, {}, "__complete cancel aaaa");

        ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
        ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        PriorityService priorityService = PriorityService();
        StatusService statusService = StatusService();
        ListItemRepository listItemRepository(
            configService, fileDataStorageServicePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, fileDataStorageServicePtr.get());
        ListService listService(ioService, configService, listRepository, bus);

        // Create an instance of CommandAutocompleteService
        ListRuleRepository listRuleRepository(&ruleSerializer, init.getListRulesFilePath());
        ListRuleService listRuleService(ioService, listRuleRepository, listService, configService);
        CommandAutoCompleteUseCase autocompleteService(
            ioService, commandService, listService, listItemService, listRuleService);
        ListName currentList = CurrentList(configService).determine(command);

        // Test getCompletion function
        REQUIRE_NOTHROW(autocompleteService.execute(command, currentList));

        // Capture the printed output of getCompletion()
        std::string printedString = captureGetCompletionOutput(autocompleteService, command, currentList);
        std::string expectedString = "aaaa bbbb\n";
        REQUIRE(printedString == expectedString);
    }

    SECTION("Autocomplete commands: __complete increase")
    {
        Command command = Command("__complete", { "increase" }, {}, "__complete increase");

        ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
        ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        PriorityService priorityService = PriorityService();
        StatusService statusService = StatusService();
        ListItemRepository listItemRepository(
            configService, fileDataStorageServicePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, fileDataStorageServicePtr.get());
        ListService listService(ioService, configService, listRepository, bus);

        // Create an instance of CommandAutocompleteService
        ListRuleRepository listRuleRepository(&ruleSerializer, init.getListRulesFilePath());
        ListRuleService listRuleService(ioService, listRuleRepository, listService, configService);
        CommandAutoCompleteUseCase autocompleteService(
            ioService, commandService, listService, listItemService, listRuleService);
        ListName currentList = CurrentList(configService).determine(command);

        // Test getCompletion function
        REQUIRE_NOTHROW(autocompleteService.execute(command, currentList));

        // Capture the printed output of getCompletion()
        std::string printedString = captureGetCompletionOutput(autocompleteService, command, currentList);
        std::string expectedString = "aaaa bbbb\n";
        REQUIRE(printedString == expectedString);
    }

    SECTION("Autocomplete commands: __complete increase aaaa")
    {
        Command command = Command("__complete", { "increase", "aaaa" }, {}, "__complete increase aaaa");

        ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
        ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        PriorityService priorityService = PriorityService();
        StatusService statusService = StatusService();
        ListItemRepository listItemRepository(
            configService, fileDataStorageServicePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, fileDataStorageServicePtr.get());
        ListService listService(ioService, configService, listRepository, bus);

        // Create an instance of CommandAutocompleteService
        ListRuleRepository listRuleRepository(&ruleSerializer, init.getListRulesFilePath());
        ListRuleService listRuleService(ioService, listRuleRepository, listService, configService);
        CommandAutoCompleteUseCase autocompleteService(
            ioService, commandService, listService, listItemService, listRuleService);
        ListName currentList = CurrentList(configService).determine(command);

        // Test getCompletion function
        REQUIRE_NOTHROW(autocompleteService.execute(command, currentList));

        // Capture the printed output of getCompletion()
        std::string printedString = captureGetCompletionOutput(autocompleteService, command, currentList);
        std::string expectedString = "aaaa bbbb\n";
        REQUIRE(printedString == expectedString);
    }

    SECTION("Autocomplete commands: __complete decrease")
    {
        Command command = Command("__complete", { "decrease" }, {}, "__complete decrease");

        ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
        ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        PriorityService priorityService = PriorityService();
        StatusService statusService = StatusService();
        ListItemRepository listItemRepository(
            configService, fileDataStorageServicePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, fileDataStorageServicePtr.get());
        ListService listService(ioService, configService, listRepository, bus);

        // Create an instance of CommandAutocompleteService
        ListRuleRepository listRuleRepository(&ruleSerializer, init.getListRulesFilePath());
        ListRuleService listRuleService(ioService, listRuleRepository, listService, configService);
        CommandAutoCompleteUseCase autocompleteService(
            ioService, commandService, listService, listItemService, listRuleService);
        ListName currentList = CurrentList(configService).determine(command);

        // Test getCompletion function
        REQUIRE_NOTHROW(autocompleteService.execute(command, currentList));

        // Capture the printed output of getCompletion()
        std::string printedString = captureGetCompletionOutput(autocompleteService, command, currentList);
        std::string expectedString = "aaaa bbbb\n";
        REQUIRE(printedString == expectedString);
    }

    SECTION("Autocomplete commands: __complete decrease aaaa")
    {
        Command command = Command("__complete", { "decrease", "aaaa" }, {}, "__complete decrease aaaa");

        ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
        ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        PriorityService priorityService = PriorityService();
        StatusService statusService = StatusService();
        ListItemRepository listItemRepository(
            configService, fileDataStorageServicePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, fileDataStorageServicePtr.get());
        ListService listService(ioService, configService, listRepository, bus);

        // Create an instance of CommandAutocompleteService
        ListRuleRepository listRuleRepository(&ruleSerializer, init.getListRulesFilePath());
        ListRuleService listRuleService(ioService, listRuleRepository, listService, configService);
        CommandAutoCompleteUseCase autocompleteService(
            ioService, commandService, listService, listItemService, listRuleService);
        ListName currentList = CurrentList(configService).determine(command);

        // Test getCompletion function
        REQUIRE_NOTHROW(autocompleteService.execute(command, currentList));

        // Capture the printed output of getCompletion()
        std::string printedString = captureGetCompletionOutput(autocompleteService, command, currentList);
        std::string expectedString = "aaaa bbbb\n";
        REQUIRE(printedString == expectedString);
    }

    SECTION("Autocomplete commands: __complete append")
    {
        Command command = Command("__complete", { "append" }, {}, "__complete append");

        ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
        ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        PriorityService priorityService = PriorityService();
        StatusService statusService = StatusService();
        ListItemRepository listItemRepository(
            configService, fileDataStorageServicePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, fileDataStorageServicePtr.get());
        ListService listService(ioService, configService, listRepository, bus);

        // Create an instance of CommandAutocompleteService
        ListRuleRepository listRuleRepository(&ruleSerializer, init.getListRulesFilePath());
        ListRuleService listRuleService(ioService, listRuleRepository, listService, configService);
        CommandAutoCompleteUseCase autocompleteService(
            ioService, commandService, listService, listItemService, listRuleService);
        ListName currentList = CurrentList(configService).determine(command);

        // Test getCompletion function
        REQUIRE_NOTHROW(autocompleteService.execute(command, currentList));

        // Capture the printed output of getCompletion()
        std::string printedString = captureGetCompletionOutput(autocompleteService, command, currentList);
        std::string expectedString = "aaaa bbbb\n";
        REQUIRE(printedString == expectedString);
    }

    SECTION("Autocomplete commands: __complete append aaaa")
    {
        Command command = Command("__complete", { "append", "aaaa" }, {}, "__complete append aaaa");

        ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
        ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        PriorityService priorityService = PriorityService();
        StatusService statusService = StatusService();
        ListItemRepository listItemRepository(
            configService, fileDataStorageServicePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, fileDataStorageServicePtr.get());
        ListService listService(ioService, configService, listRepository, bus);

        // Create an instance of CommandAutocompleteService
        ListRuleRepository listRuleRepository(&ruleSerializer, init.getListRulesFilePath());
        ListRuleService listRuleService(ioService, listRuleRepository, listService, configService);
        CommandAutoCompleteUseCase autocompleteService(
            ioService, commandService, listService, listItemService, listRuleService);
        ListName currentList = CurrentList(configService).determine(command);

        // Test getCompletion function
        REQUIRE_NOTHROW(autocompleteService.execute(command, currentList));

        // Capture the printed output of getCompletion()
        std::string printedString = captureGetCompletionOutput(autocompleteService, command, currentList);
        std::string expectedString = "";
        REQUIRE(printedString == expectedString);
    }

    SECTION("Autocomplete commands: __complete prepend")
    {
        Command command = Command("__complete", { "prepend" }, {}, "__complete prepend");

        ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
        ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        PriorityService priorityService = PriorityService();
        StatusService statusService = StatusService();
        ListItemRepository listItemRepository(
            configService, fileDataStorageServicePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, fileDataStorageServicePtr.get());
        ListService listService(ioService, configService, listRepository, bus);

        // Create an instance of CommandAutocompleteService
        ListRuleRepository listRuleRepository(&ruleSerializer, init.getListRulesFilePath());
        ListRuleService listRuleService(ioService, listRuleRepository, listService, configService);
        CommandAutoCompleteUseCase autocompleteService(
            ioService, commandService, listService, listItemService, listRuleService);
        ListName currentList = CurrentList(configService).determine(command);

        // Test getCompletion function
        REQUIRE_NOTHROW(autocompleteService.execute(command, currentList));

        // Capture the printed output of getCompletion()
        std::string printedString = captureGetCompletionOutput(autocompleteService, command, currentList);
        std::string expectedString = "aaaa bbbb\n";
        REQUIRE(printedString == expectedString);
    }

    SECTION("Autocomplete commands: __complete prepend aaaa")
    {
        Command command = Command("__complete", { "prepend", "aaaa" }, {}, "__complete prepend aaaa");

        ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
        ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        PriorityService priorityService = PriorityService();
        StatusService statusService = StatusService();
        ListItemRepository listItemRepository(
            configService, fileDataStorageServicePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, fileDataStorageServicePtr.get());
        ListService listService(ioService, configService, listRepository, bus);

        // Create an instance of CommandAutocompleteService
        ListRuleRepository listRuleRepository(&ruleSerializer, init.getListRulesFilePath());
        ListRuleService listRuleService(ioService, listRuleRepository, listService, configService);
        CommandAutoCompleteUseCase autocompleteService(
            ioService, commandService, listService, listItemService, listRuleService);
        ListName currentList = CurrentList(configService).determine(command);

        // Test getCompletion function
        REQUIRE_NOTHROW(autocompleteService.execute(command, currentList));

        // Capture the printed output of getCompletion()
        std::string printedString = captureGetCompletionOutput(autocompleteService, command, currentList);
        std::string expectedString = "";
        REQUIRE(printedString == expectedString);
    }

    SECTION("Autocomplete commands: __complete deadline")
    {
        Command command = Command("__complete", { "deadline", "today" }, {}, "__complete deadline today");

        ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
        ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        PriorityService priorityService = PriorityService();
        StatusService statusService = StatusService();
        ListItemRepository listItemRepository(
            configService, fileDataStorageServicePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, fileDataStorageServicePtr.get());
        ListService listService(ioService, configService, listRepository, bus);

        // Create an instance of CommandAutocompleteService
        ListRuleRepository listRuleRepository(&ruleSerializer, init.getListRulesFilePath());
        ListRuleService listRuleService(ioService, listRuleRepository, listService, configService);
        CommandAutoCompleteUseCase autocompleteService(
            ioService, commandService, listService, listItemService, listRuleService);
        ListName currentList = CurrentList(configService).determine(command);

        // Test getCompletion function
        REQUIRE_NOTHROW(autocompleteService.execute(command, currentList));

        // Capture the printed output of getCompletion()
        std::string printedString = captureGetCompletionOutput(autocompleteService, command, currentList);
        std::string expectedString = "aaaa bbbb\n";
        REQUIRE(printedString == expectedString);
    }

    SECTION("Autocomplete commands: __complete deadline aaaa")
    {
        Command command = Command("__complete", { "deadline" }, {}, "__complete deadline");

        ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
        ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        PriorityService priorityService = PriorityService();
        StatusService statusService = StatusService();
        ListItemRepository listItemRepository(
            configService, fileDataStorageServicePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, fileDataStorageServicePtr.get());
        ListService listService(ioService, configService, listRepository, bus);

        // Create an instance of CommandAutocompleteService
        ListRuleRepository listRuleRepository(&ruleSerializer, init.getListRulesFilePath());
        ListRuleService listRuleService(ioService, listRuleRepository, listService, configService);
        CommandAutoCompleteUseCase autocompleteService(
            ioService, commandService, listService, listItemService, listRuleService);
        ListName currentList = CurrentList(configService).determine(command);

        // Test getCompletion function
        REQUIRE_NOTHROW(autocompleteService.execute(command, currentList));

        // Capture the printed output of getCompletion()
        std::string printedString = captureGetCompletionOutput(autocompleteService, command, currentList);
        std::string expectedString = "today tomorrow monday tuesday wednesday thursday friday saturday sunday "
                                     "next-week next-month next-year reset\n";
        REQUIRE(printedString == expectedString);
    }

    SECTION("Autocomplete commands: __complete move")
    {
        Command command = Command("__complete", { "move" }, {}, "__complete move");

        ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
        ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        PriorityService priorityService = PriorityService();
        StatusService statusService = StatusService();
        ListItemRepository listItemRepository(
            configService, fileDataStorageServicePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, fileDataStorageServicePtr.get());
        ListService listService(ioService, configService, listRepository, bus);

        // Create an instance of CommandAutocompleteService
        ListRuleRepository listRuleRepository(&ruleSerializer, init.getListRulesFilePath());
        ListRuleService listRuleService(ioService, listRuleRepository, listService, configService);
        CommandAutoCompleteUseCase autocompleteService(
            ioService, commandService, listService, listItemService, listRuleService);
        ListName currentList = CurrentList(configService).determine(command);

        // Test getCompletion function
        REQUIRE_NOTHROW(autocompleteService.execute(command, currentList));

        // Capture the printed output of getCompletion()
        std::string printedString = captureGetCompletionOutput(autocompleteService, command, currentList);
        std::string expectedString = "aaaa bbbb\n";
        REQUIRE(printedString == expectedString);
    }

    SECTION("Autocomplete commands: __complete move aaaa")
    {
        Command command = Command("__complete", { "move", "aaaa" }, {}, "__complete move aaaa");

        ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
        ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        PriorityService priorityService = PriorityService();
        StatusService statusService = StatusService();
        ListItemRepository listItemRepository(
            configService, fileDataStorageServicePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, fileDataStorageServicePtr.get());
        ListService listService(ioService, configService, listRepository, bus);

        // Create an instance of CommandAutocompleteService
        ListRuleRepository listRuleRepository(&ruleSerializer, init.getListRulesFilePath());
        ListRuleService listRuleService(ioService, listRuleRepository, listService, configService);
        CommandAutoCompleteUseCase autocompleteService(
            ioService, commandService, listService, listItemService, listRuleService);
        ListName currentList = CurrentList(configService).determine(command);

        // Test getCompletion function
        REQUIRE_NOTHROW(autocompleteService.execute(command, currentList));

        // Capture the printed output of getCompletion()
        std::string printedString = captureGetCompletionOutput(autocompleteService, command, currentList);
        std::string expectedString = "aaaa bbbb\n";
        REQUIRE(printedString == expectedString);
    }

    SECTION("Autocomplete commands: __complete move aaaa --to")
    {
        Command command = Command("__complete", { "move", "aaaa" }, { { "to", "" } }, "__complete move aaaa --to");

        ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
        ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        PriorityService priorityService = PriorityService();
        StatusService statusService = StatusService();
        ListItemRepository listItemRepository(
            configService, fileDataStorageServicePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, fileDataStorageServicePtr.get());
        ListService listService(ioService, configService, listRepository, bus);

        // Create an instance of CommandAutocompleteService
        ListRuleRepository listRuleRepository(&ruleSerializer, init.getListRulesFilePath());
        ListRuleService listRuleService(ioService, listRuleRepository, listService, configService);
        CommandAutoCompleteUseCase autocompleteService(
            ioService, commandService, listService, listItemService, listRuleService);
        ListName currentList = CurrentList(configService).determine(command);

        // Test getCompletion function
        REQUIRE_NOTHROW(autocompleteService.execute(command, currentList));

        // Capture the printed output of getCompletion()
        std::string printedString = captureGetCompletionOutput(autocompleteService, command, currentList);
        std::string expectedString = "tempList2Name tempListName\n";
        REQUIRE(printedString == expectedString);
    }

    SECTION("Autocomplete commands: __complete mv aaaa --to tempList2")
    {
        Command command =
            Command("__complete", { "mv", "aaaa" }, { { "to", "tempList2" } }, "__complete mv aaaa --to tempList2");

        ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
        ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        PriorityService priorityService = PriorityService();
        StatusService statusService = StatusService();
        ListItemRepository listItemRepository(
            configService, fileDataStorageServicePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, fileDataStorageServicePtr.get());
        ListService listService(ioService, configService, listRepository, bus);

        // Create an instance of CommandAutocompleteService
        ListRuleRepository listRuleRepository(&ruleSerializer, init.getListRulesFilePath());
        ListRuleService listRuleService(ioService, listRuleRepository, listService, configService);
        CommandAutoCompleteUseCase autocompleteService(
            ioService, commandService, listService, listItemService, listRuleService);
        ListName currentList = CurrentList(configService).determine(command);

        // Test getCompletion function
        REQUIRE_NOTHROW(autocompleteService.execute(command, currentList));

        // Capture the printed output of getCompletion()
        std::string printedString = captureGetCompletionOutput(autocompleteService, command, currentList);
        std::string expectedString = "tempList2Name tempListName\n";
        REQUIRE(printedString == expectedString);
    }

    SECTION("Autocomplete commands: __complete archive")
    {

        installation.wipe();
        installation.make();

        Command command = Command("__complete", { "archive" }, {}, "__complete archive");

        ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
        ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        PriorityService priorityService = PriorityService();
        StatusService statusService = StatusService();
        ListItemRepository listItemRepository(
            configService, fileDataStorageServicePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, fileDataStorageServicePtr.get());
        ListService listService(ioService, configService, listRepository, bus);

        // Create an instance of CommandAutocompleteService
        ListRuleRepository listRuleRepository(&ruleSerializer, init.getListRulesFilePath());
        ListRuleService listRuleService(ioService, listRuleRepository, listService, configService);
        CommandAutoCompleteUseCase autocompleteService(
            ioService, commandService, listService, listItemService, listRuleService);
        ListName currentList = CurrentList(configService).determine(command);

        // Test getCompletion function
        REQUIRE_NOTHROW(autocompleteService.execute(command, currentList));

        // Capture the printed output of getCompletion()
        std::string printedString = captureGetCompletionOutput(autocompleteService, command, currentList);
        std::string expectedString = "aaaa bbbb\n";
        REQUIRE(printedString == expectedString);
    }

    // ---- parent / child and reassign ------------------------------------------------------

    auto completionOf = [&](Command command) {
        ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
        ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        PriorityService priorityService = PriorityService();
        StatusService statusService = StatusService();
        ListItemRepository listItemRepository(
            configService, fileDataStorageServicePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());
        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, fileDataStorageServicePtr.get());
        ListService listService(ioService, configService, listRepository, bus);
        ListRuleRepository listRuleRepository(&ruleSerializer, init.getListRulesFilePath());
        ListRuleService listRuleService(ioService, listRuleRepository, listService, configService);
        CommandAutoCompleteUseCase autocompleteService(
            ioService, commandService, listService, listItemService, listRuleService);
        ListName currentList = CurrentList(configService).determine(command);
        return captureGetCompletionOutput(autocompleteService, command, currentList);
    };

    SECTION("Autocomplete commands: attach / detach / reassign suggest the item ids")
    {
        for (const std::string name : { "attach", "detach", "reassign" }) {
            REQUIRE(completionOf(Command("__complete", { name }, {}, "__complete " + name)) == "aaaa bbbb\n");
        }
    }

    SECTION("Autocomplete commands: add / attach --to suggest the item ids, not the lists")
    {
        REQUIRE(completionOf(Command("__complete", { "add", "child" }, { { "to", "" } }, "__complete add child --to")) ==
                "aaaa bbbb\n");
        REQUIRE(completionOf(Command(
                    "__complete", { "attach", "bbbb" }, { { "to", "" } }, "__complete attach bbbb --to")) == "aaaa bbbb\n");
        // a complete id: the option is done, attach goes on suggesting the ids to attach
        REQUIRE(completionOf(Command(
                    "__complete", { "attach", "bbbb" }, { { "to", "aaaa" } }, "__complete attach bbbb --to aaaa")) ==
                "aaaa bbbb\n");
    }

    SECTION("Autocomplete commands: a complete --to / --id does not hide the other options")
    {
        std::string priorities = PriorityService().getNamesAsString() + "\n";
        std::string statuses = StatusService().getCommandNamesAsString() + "\n";

        REQUIRE(completionOf(Command("__complete",
                                     { "add", "child" },
                                     { { "to", "aaaa" }, { "priority", "" } },
                                     "__complete add child --to aaaa --priority")) == priorities);
        REQUIRE(completionOf(Command("__complete",
                                     { "add", "child" },
                                     { { "to", "aaaa" }, { "status", "" } },
                                     "__complete add child --to aaaa --status")) == statuses);
        REQUIRE(completionOf(Command("__complete",
                                     { "add", "server" },
                                     { { "id", "srv1" }, { "priority", "" } },
                                     "__complete add server --id srv1 --priority")) == priorities);
        REQUIRE(completionOf(Command("__complete",
                                     { "reassign", "aaaa" },
                                     { { "to", "cccc" }, { "priority", "" } },
                                     "__complete reassign aaaa --to cccc --priority")) == priorities);
    }

    SECTION("Autocomplete commands: --deadline suggests the deadlines only while its value is not complete")
    {
        std::string deadlines = "today tomorrow monday tuesday wednesday thursday friday saturday sunday next-week "
                                "next-month next-year reset\n";

        REQUIRE(completionOf(Command("__complete", { "add", "foo" }, { { "deadline", "" } }, "__complete add foo -x")) ==
                deadlines);
        REQUIRE(completionOf(Command(
                    "__complete", { "add", "foo" }, { { "deadline", "tod" } }, "__complete add foo -x tod")) == deadlines);
        // a complete deadline: nothing more to suggest for add
        REQUIRE(completionOf(
                    Command("__complete", { "add", "foo" }, { { "deadline", "today" } }, "__complete add foo -x today"))
                    .empty());
        // a complete deadline does not hide the other options
        REQUIRE(completionOf(Command("__complete",
                                     { "add", "foo" },
                                     { { "deadline", "today" }, { "priority", "" } },
                                     "__complete add foo -x today -p")) == PriorityService().getNamesAsString() + "\n");
    }

    SECTION("Autocomplete commands: restore separates the archived ids from the deleted ids")
    {
        installation.wipe();
        installation.make();

        Command command = Command("__complete", { "restore" }, {}, "__complete restore");
        ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
        ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        PriorityService priorityService = PriorityService();
        StatusService statusService = StatusService();
        ListItemRepository listItemRepository(
            configService, fileDataStorageServicePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());
        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, fileDataStorageServicePtr.get());
        ListService listService(ioService, configService, listRepository, bus);

        // one item in the archive, one in the delete list
        ListName listName = CurrentList(configService).determine(command);
        ListName archiveName = ListName::createVariant(listName, "archive");
        ListName deleteName = ListName::createVariant(listName, "delete");
        std::string archivedId = listItemService.moveToVariant("aaaa", listName, archiveName);
        std::string deletedId = listItemService.moveToVariant("bbbb", listName, deleteName);

        REQUIRE(completionOf(command) == archivedId + " " + deletedId + "\n");
    }

    SECTION("Autocomplete commands: block suggests the item ids")
    {
        REQUIRE(completionOf(Command("__complete", { "block" }, {}, "__complete block")) == "aaaa bbbb\n");
        REQUIRE(completionOf(Command("__complete", { "block", "aaaa" }, {}, "__complete block aaaa")) == "aaaa bbbb\n");
    }

    SECTION("Autocomplete commands: reassign --to suggests nothing; move --to still suggests the lists")
    {
        REQUIRE(
            completionOf(Command("__complete", { "reassign", "aaaa" }, { { "to", "" } }, "__complete reassign aaaa --to"))
                .empty());
        REQUIRE(completionOf(Command("__complete", { "move", "aaaa" }, { { "to", "" } }, "__complete move aaaa --to"))
                    .find("tempList2Name") != std::string::npos);
    }

    SECTION("Autocomplete commands: add --id suggests nothing (a new id is typed)")
    {
        REQUIRE(completionOf(Command("__complete", { "add", "server" }, { { "id", "" } }, "__complete add server --id"))
                    .empty());
    }

    SECTION("Autocomplete commands: a word starting with - suggests the short options, -- the long options")
    {
        CommandOption options = CommandOption();
        std::string shortNames = options.getShortNamesAsString() + "\n";
        std::string longNames = options.getLongNamesAsString() + "\n";

        REQUIRE(completionOf(Command("__complete", { "-" }, {}, "__complete -")) == shortNames);
        REQUIRE(completionOf(Command("__complete", { "add", "foo", "-" }, {}, "__complete add foo -")) == shortNames);
        REQUIRE(completionOf(Command("__complete", { "--" }, {}, "__complete --")) == longNames);
        REQUIRE(completionOf(Command("__complete", { "add", "foo", "--pr" }, {}, "__complete add foo --pr")) == longNames);
        // a title starting with a dash (it contains a space) is not an option
        REQUIRE(completionOf(Command("__complete", { "add", "- foo bar" }, {}, "__complete add - foo bar")).empty());
    }

    SECTION("Autocomplete: set suggests the types, then nothing until --to, which suggests the ids")
    {
        const std::string types = "default feature bug quick chore external \n";
        REQUIRE(completionOf(Command("__complete", { "set" }, {}, "__complete set")) == types);
        REQUIRE(completionOf(Command("__complete", { "set", "fea" }, {}, "__complete set fea")) == types);
        // after the type: --to is still to type, no id
        REQUIRE(completionOf(Command("__complete", { "set", "feature" }, {}, "__complete set feature")).empty());
        REQUIRE(completionOf(Command("__complete", { "set", "feature", "aaaa" }, {}, "__complete set feature aaaa"))
                    .empty());

        const std::string ids =
            completionOf(Command("__complete", { "set", "feature" }, { { "to", "" } }, "__complete set feature --to"));
        REQUIRE_FALSE(ids.empty());
        REQUIRE(ids.find("feature") == std::string::npos);

        // --to {id} given: the other ids follow
        const std::string firstId = ids.substr(0, ids.find_first_of(" \n"));
        REQUIRE(
            completionOf(Command(
                "__complete", { "set", "feature" }, { { "to", firstId } }, "__complete set feature --to " + firstId)) ==
            ids);
    }

    SECTION("Autocomplete: type suggests its actions, the removable types, then the colors")
    {
        REQUIRE(completionOf(Command("__complete", { "type" }, {}, "__complete type")) == "list add remove\n");
        REQUIRE(completionOf(Command("__complete", { "type", "re" }, {}, "__complete type re")) == "list add remove\n");
        REQUIRE(completionOf(Command("__complete", { "type", "remove" }, {}, "__complete type remove")) ==
                "feature bug quick chore external \n");
        REQUIRE(
            completionOf(Command("__complete", { "type", "remove", "bug" }, {}, "__complete type remove bug")).empty());
        REQUIRE(completionOf(Command("__complete", { "type", "add" }, {}, "__complete type add")).empty());
        const std::string colors =
            completionOf(Command("__complete", { "type", "add", "spike" }, {}, "__complete type add spike"));
        REQUIRE(colors.rfind("red light-red green", 0) == 0);
        REQUIRE(completionOf(
                    Command("__complete", { "type", "add", "spike", "cyan" }, {}, "__complete type add spike cyan"))
                    .empty());
    }

    // ---- list rules ------------------------------------------------------------------------

    SECTION("Autocomplete: use --when suggests the rule types until one is typed")
    {
        REQUIRE(completionOf(Command(
                    "__complete", { "use", "tempListName" }, { { "when", "" } }, "__complete use x --when")) == "dir:\n");
        REQUIRE(completionOf(Command(
                    "__complete", { "use", "tempListName" }, { { "when", "di" } }, "__complete use x -w di")) == "dir:\n");
        REQUIRE(completionOf(
                    Command("__complete", { "use", "tempListName" }, { { "when", "dir:~" } }, "__complete use x -w dir:~"))
                    .find("dir:") == std::string::npos);
    }

    SECTION("Autocomplete: list rules suggests its actions, then the rule ids")
    {
        CsvSerializer csv(ioService);
        ListRuleRepository rules(&csv, init.getListRulesFilePath());
        rules.save(
            { ListRuleEntity("ab12", "dir", "~", "tempListName"), ListRuleEntity("cd34", "dir", "/", "tempListName") });

        REQUIRE(completionOf(Command("__complete", { "list", "rules" }, {}, "__complete list rules")) ==
                "remove pause resume\n");
        REQUIRE(completionOf(Command("__complete", { "list", "rules", "pa" }, {}, "__complete list rules pa")) ==
                "remove pause resume\n");
        REQUIRE(completionOf(Command("__complete", { "list", "rules", "pause" }, {}, "__complete list rules pause")) ==
                "ab12 cd34\n");
        REQUIRE(completionOf(
                    Command("__complete", { "list", "rules", "pause", "ab12" }, {}, "__complete list rules pause ab12"))
                    .empty());
        std::filesystem::remove(init.getListRulesFilePath());
    }
}
