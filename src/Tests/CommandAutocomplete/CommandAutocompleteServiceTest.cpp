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
        Command command = Command("commands", {}, {}, "commands");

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

    SECTION("Autocomplete commands: commands show")
    {
        Command command = Command("commands", { "show" }, {}, "commands show");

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

    SECTION("Autocomplete commands: commands show tempListName")
    {
        Command command = Command("commands", { "show", "tempListName" }, {}, "commands show tempListName");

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

    SECTION("Autocomplete commands: commands add")
    {
        Command command = Command("commands", { "add" }, {}, "commands add");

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

    SECTION("Autocomplete commands: commands add -p urg")
    {
        Command command = Command("commands", { "add" }, { { "priority", "urg" } }, "commands add -p urg");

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

    SECTION("Autocomplete commands: commands add -p major")
    {
        Command command = Command("commands", { "add" }, { { "priority", "major" } }, "commands add -p major");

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

    SECTION("Autocomplete commands: commands add -s")
    {
        Command command = Command("commands", { "add" }, { { "status", "" } }, "commands add -s");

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

    SECTION("Autocomplete commands: commands add -s to-")
    {
        Command command = Command("commands", { "add" }, { { "status", "to-" } }, "commands add -s to-");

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

    SECTION("Autocomplete commands: commands add -s to-do")
    {
        Command command = Command("commands", { "add" }, { { "status", "queued" } }, "commands add -s to-do");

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

    SECTION("Autocomplete commands: commands add ceci est un test")
    {
        Command command =
            Command("commands", { "add", "ceci", "est", "un", "test" }, {}, "commands add ceci est un test");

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

    SECTION("Autocomplete commands: commands add with list")
    {
        Command command =
            Command("commands", { "add" }, { { "list", "tempListName" } }, "commands -l tempListName add");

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

    SECTION("Autocomplete commands: commands add with list and priority")
    {
        Command command = Command("commands",
                                  { "add" },
                                  { { "list", "tempListName" }, { "priority", "normal" } },
                                  "commands -l tempListName -p normal add");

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

    SECTION("Autocomplete commands: commands -l tempListName")
    {
        Command command = Command("commands", {}, { { "list", "tempListName" } }, "commands -l tempListName");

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

    SECTION("Autocomplete commands: commands add -l test2")
    {
        Command command = Command("commands", { "add" }, { { "list", "test2" } }, "commands add -l test2");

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

    SECTION("Autocomplete commands: commands add -l wrongList")
    {
        Command command = Command("commands", { "add" }, { { "list", "wrongList" } }, "commands -l wrongList add");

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

    SECTION("Autocomplete commands: commands edit")
    {
        Command command = Command("commands", { "edit" }, {}, "commands edit");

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

    SECTION("Autocomplete commands: commands edit aaaa")
    {
        Command command = Command("commands", { "edit", "aaaa" }, {}, "commands edit aaaa");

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

    SECTION("Autocomplete commands: commands edit aaaa test")
    {
        Command command = Command("commands", { "edit", "aaaa", "test" }, {}, "commands edit aaaa test");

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

    SECTION("Autocomplete commands: commands wrong")
    {
        Command command = Command("commands", { "wrong" }, {}, "commands wrong");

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

    SECTION("Autocomplete commands: commands com")
    {
        Command command = Command("commands", { "com" }, {}, "commands com");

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

    SECTION("Autocomplete commands: commands -l tempListName com")
    {
        Command command =
            Command("commands", { "com" }, { { "list", "tempListName" } }, "commands -l tempListName com");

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

    SECTION("Autocomplete commands: commands -l")
    {
        Command command = Command("commands", {}, { { "list", "" } }, "commands -l");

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

    SECTION("Autocomplete commands: commands print")
    {
        Command command = Command("commands", { "print" }, {}, "commands print");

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

    SECTION("Autocomplete commands: commands list")
    {
        Command command = Command("commands", { "list" }, {}, "commands list");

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

    SECTION("Autocomplete commands: commands list add")
    {
        Command command = Command("commands", { "list", "add" }, {}, "commands list add");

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

    SECTION("Autocomplete commands: commands list rename")
    {
        Command command = Command("commands", { "list", "rename" }, {}, "commands list rename");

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

    SECTION("Autocomplete commands: commands list rename tempListName")
    {
        Command command =
            Command("commands", { "list", "rename", "tempListName" }, {}, "commands list rename tempListName");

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

    SECTION("Autocomplete commands: commands list rename tempListName -l tempList2Name")
    {
        Command command = Command("commands",
                                  { "list", "rename", "tempListName" },
                                  { { "list", "tempList2Name" } },
                                  "commands list rename tempListName -l tempList2Name");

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

    SECTION("Autocomplete commands: commands list remove")
    {
        Command command = Command("commands", { "list", "remove" }, {}, "commands list remove");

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

    SECTION("Autocomplete commands: commands list copy")
    {
        Command command = Command("commands", { "list", "copy" }, {}, "commands list copy");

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

    SECTION("Autocomplete commands: commands list show")
    {
        Command command = Command("commands", { "list", "show" }, {}, "commands list show");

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

    SECTION("Autocomplete commands: commands use")
    {
        Command command = Command("commands", { "use" }, {}, "commands use");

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

    SECTION("Autocomplete commands: commands use tempListName")
    {
        Command command = Command("commands", { "use", "tempListName" }, {}, "commands use tempListName");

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

    SECTION("Autocomplete commands: commands remove")
    {
        Command command = Command("commands", { "remove" }, {}, "commands remove");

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

    SECTION("Autocomplete commands: commands remove aaaa")
    {
        Command command = Command("commands", { "remove", "aaaa" }, {}, "commands remove aaaa");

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

    SECTION("Autocomplete commands: commands reset")
    {
        Command command = Command("commands", { "reset" }, {}, "commands reset");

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

    SECTION("Autocomplete commands: commands reset aaaa")
    {
        Command command = Command("commands", { "reset", "aaaa" }, {}, "commands reset aaaa");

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

    SECTION("Autocomplete commands: commands pause")
    {
        Command command = Command("commands", { "pause" }, {}, "commands pause");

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

    SECTION("Autocomplete commands: commands pause aaaa")
    {
        Command command = Command("commands", { "pause", "aaaa" }, {}, "commands pause aaaa");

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

    SECTION("Autocomplete commands: commands complete")
    {
        Command command = Command("commands", { "complete" }, {}, "commands complete");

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

    SECTION("Autocomplete commands: commands complete aaaa")
    {
        Command command = Command("commands", { "complete", "aaaa" }, {}, "commands complete aaaa");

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

    SECTION("Autocomplete commands: commands cancel")
    {
        Command command = Command("commands", { "cancel" }, {}, "commands cancel");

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

    SECTION("Autocomplete commands: commands cancel aaaa")
    {
        Command command = Command("commands", { "cancel", "aaaa" }, {}, "commands cancel aaaa");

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

    SECTION("Autocomplete commands: commands increase")
    {
        Command command = Command("commands", { "increase" }, {}, "commands increase");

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

    SECTION("Autocomplete commands: commands increase aaaa")
    {
        Command command = Command("commands", { "increase", "aaaa" }, {}, "commands increase aaaa");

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

    SECTION("Autocomplete commands: commands decrease")
    {
        Command command = Command("commands", { "decrease" }, {}, "commands decrease");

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

    SECTION("Autocomplete commands: commands decrease aaaa")
    {
        Command command = Command("commands", { "decrease", "aaaa" }, {}, "commands decrease aaaa");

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

    SECTION("Autocomplete commands: commands append")
    {
        Command command = Command("commands", { "append" }, {}, "commands append");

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

    SECTION("Autocomplete commands: commands append aaaa")
    {
        Command command = Command("commands", { "append", "aaaa" }, {}, "commands append aaaa");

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

    SECTION("Autocomplete commands: commands prepend")
    {
        Command command = Command("commands", { "prepend" }, {}, "commands prepend");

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

    SECTION("Autocomplete commands: commands prepend aaaa")
    {
        Command command = Command("commands", { "prepend", "aaaa" }, {}, "commands prepend aaaa");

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

    SECTION("Autocomplete commands: commands deadline")
    {
        Command command = Command("commands", { "deadline", "today" }, {}, "commands deadline today");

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

    SECTION("Autocomplete commands: commands deadline aaaa")
    {
        Command command = Command("commands", { "deadline" }, {}, "commands deadline");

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

    SECTION("Autocomplete commands: commands move")
    {
        Command command = Command("commands", { "move" }, {}, "commands move");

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

    SECTION("Autocomplete commands: commands move aaaa")
    {
        Command command = Command("commands", { "move", "aaaa" }, {}, "commands move aaaa");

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

    SECTION("Autocomplete commands: commands move aaaa --to")
    {
        Command command = Command("commands", { "move", "aaaa" }, { { "to", "" } }, "commands move aaaa --to");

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

    SECTION("Autocomplete commands: commands mv aaaa --to tempList2")
    {
        Command command =
            Command("commands", { "mv", "aaaa" }, { { "to", "tempList2" } }, "commands mv aaaa --to tempList2");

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

    SECTION("Autocomplete commands: commands archive")
    {

        installation.wipe();
        installation.make();

        Command command = Command("commands", { "archive" }, {}, "commands archive");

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
            REQUIRE(completionOf(Command("commands", { name }, {}, "commands " + name)) == "aaaa bbbb\n");
        }
    }

    SECTION("Autocomplete commands: add / attach --to suggest the item ids, not the lists")
    {
        REQUIRE(completionOf(Command("commands", { "add", "child" }, { { "to", "" } }, "commands add child --to")) ==
                "aaaa bbbb\n");
        REQUIRE(completionOf(Command(
                    "commands", { "attach", "bbbb" }, { { "to", "" } }, "commands attach bbbb --to")) == "aaaa bbbb\n");
        // a complete id: the option is done, attach goes on suggesting the ids to attach
        REQUIRE(completionOf(Command(
                    "commands", { "attach", "bbbb" }, { { "to", "aaaa" } }, "commands attach bbbb --to aaaa")) ==
                "aaaa bbbb\n");
    }

    SECTION("Autocomplete commands: a complete --to / --id does not hide the other options")
    {
        std::string priorities = PriorityService().getNamesAsString() + "\n";
        std::string statuses = StatusService().getCommandNamesAsString() + "\n";

        REQUIRE(completionOf(Command("commands",
                                     { "add", "child" },
                                     { { "to", "aaaa" }, { "priority", "" } },
                                     "commands add child --to aaaa --priority")) == priorities);
        REQUIRE(completionOf(Command("commands",
                                     { "add", "child" },
                                     { { "to", "aaaa" }, { "status", "" } },
                                     "commands add child --to aaaa --status")) == statuses);
        REQUIRE(completionOf(Command("commands",
                                     { "add", "server" },
                                     { { "id", "srv1" }, { "priority", "" } },
                                     "commands add server --id srv1 --priority")) == priorities);
        REQUIRE(completionOf(Command("commands",
                                     { "reassign", "aaaa" },
                                     { { "to", "cccc" }, { "priority", "" } },
                                     "commands reassign aaaa --to cccc --priority")) == priorities);
    }

    SECTION("Autocomplete commands: --deadline suggests the deadlines only while its value is not complete")
    {
        std::string deadlines = "today tomorrow monday tuesday wednesday thursday friday saturday sunday next-week "
                                "next-month next-year reset\n";

        REQUIRE(completionOf(Command("commands", { "add", "foo" }, { { "deadline", "" } }, "commands add foo -x")) ==
                deadlines);
        REQUIRE(completionOf(Command(
                    "commands", { "add", "foo" }, { { "deadline", "tod" } }, "commands add foo -x tod")) == deadlines);
        // a complete deadline: nothing more to suggest for add
        REQUIRE(completionOf(
                    Command("commands", { "add", "foo" }, { { "deadline", "today" } }, "commands add foo -x today"))
                    .empty());
        // a complete deadline does not hide the other options
        REQUIRE(completionOf(Command("commands",
                                     { "add", "foo" },
                                     { { "deadline", "today" }, { "priority", "" } },
                                     "commands add foo -x today -p")) == PriorityService().getNamesAsString() + "\n");
    }

    SECTION("Autocomplete commands: restore separates the archived ids from the deleted ids")
    {
        installation.wipe();
        installation.make();

        Command command = Command("commands", { "restore" }, {}, "commands restore");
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
        REQUIRE(completionOf(Command("commands", { "block" }, {}, "commands block")) == "aaaa bbbb\n");
        REQUIRE(completionOf(Command("commands", { "block", "aaaa" }, {}, "commands block aaaa")) == "aaaa bbbb\n");
    }

    SECTION("Autocomplete commands: reassign --to suggests nothing; move --to still suggests the lists")
    {
        REQUIRE(
            completionOf(Command("commands", { "reassign", "aaaa" }, { { "to", "" } }, "commands reassign aaaa --to"))
                .empty());
        REQUIRE(completionOf(Command("commands", { "move", "aaaa" }, { { "to", "" } }, "commands move aaaa --to"))
                    .find("tempList2Name") != std::string::npos);
    }

    SECTION("Autocomplete commands: add --id suggests nothing (a new id is typed)")
    {
        REQUIRE(completionOf(Command("commands", { "add", "server" }, { { "id", "" } }, "commands add server --id"))
                    .empty());
    }

    SECTION("Autocomplete commands: a word starting with - suggests the short options, -- the long options")
    {
        CommandOption options = CommandOption();
        std::string shortNames = options.getShortNamesAsString() + "\n";
        std::string longNames = options.getLongNamesAsString() + "\n";

        REQUIRE(completionOf(Command("commands", { "-" }, {}, "commands -")) == shortNames);
        REQUIRE(completionOf(Command("commands", { "add", "foo", "-" }, {}, "commands add foo -")) == shortNames);
        REQUIRE(completionOf(Command("commands", { "--" }, {}, "commands --")) == longNames);
        REQUIRE(completionOf(Command("commands", { "add", "foo", "--pr" }, {}, "commands add foo --pr")) == longNames);
        // a title starting with a dash (it contains a space) is not an option
        REQUIRE(completionOf(Command("commands", { "add", "- foo bar" }, {}, "commands add - foo bar")).empty());
    }

    // ---- list rules ------------------------------------------------------------------------

    SECTION("Autocomplete: use --when suggests the rule types until one is typed")
    {
        REQUIRE(completionOf(Command(
                    "commands", { "use", "tempListName" }, { { "when", "" } }, "commands use x --when")) == "dir:\n");
        REQUIRE(completionOf(Command(
                    "commands", { "use", "tempListName" }, { { "when", "di" } }, "commands use x -w di")) == "dir:\n");
        REQUIRE(completionOf(
                    Command("commands", { "use", "tempListName" }, { { "when", "dir:~" } }, "commands use x -w dir:~"))
                    .find("dir:") == std::string::npos);
    }

    SECTION("Autocomplete: list rules suggests its actions, then the rule ids")
    {
        CsvSerializer csv(ioService);
        ListRuleRepository rules(&csv, init.getListRulesFilePath());
        rules.save(
            { ListRuleEntity("ab12", "dir", "~", "tempListName"), ListRuleEntity("cd34", "dir", "/", "tempListName") });

        REQUIRE(completionOf(Command("commands", { "list", "rules" }, {}, "commands list rules")) ==
                "remove pause resume\n");
        REQUIRE(completionOf(Command("commands", { "list", "rules", "pa" }, {}, "commands list rules pa")) ==
                "remove pause resume\n");
        REQUIRE(completionOf(Command("commands", { "list", "rules", "pause" }, {}, "commands list rules pause")) ==
                "ab12 cd34\n");
        REQUIRE(completionOf(
                    Command("commands", { "list", "rules", "pause", "ab12" }, {}, "commands list rules pause ab12"))
                    .empty());
        std::filesystem::remove(init.getListRulesFilePath());
    }
}
