#include "../../Actions/ListItemAction/AppendItemAction.h"
#include "../../Actions/ListItemAction/DeadlineItemAction.h"
#include "../../Actions/ListItemAction/EditItemAction.h"
#include "../../Actions/ListItemAction/PrependItemAction.h"
#include "../../Actions/MoveAction/CopyItemAction.h"
#include "../../Actions/TypeAction/SetTypeAction.h"
#include "../../Command/CommandOption.h"
#include "../../Command/CommandRegistry.h"
#include "../../Command/CommandService.h"
#include "../../Config/ConfigService.h"
#include "../../Events/EventBus.h"
#include "../../FileDataStorageRepositories/ConfigRepository.h"
#include "../../FileDataStorageRepositories/DescriptionRepository.h"
#include "../../FileDataStorageRepositories/ListItemRepository.h"
#include "../../FileDataStorageRepositories/ListRepository.h"
#include "../../List/CurrentList.h"
#include "../../List/ListItemService.h"
#include "../../List/ListItems/PriorityService.h"
#include "../../List/ListItems/StatusService.h"
#include "../../List/ListService.h"
#include "../../Serializers/ConfSerializer.h"
#include "../../Serializers/JsonSerializer.h"
#include "../../UseCase/TypeUseCase.h"
#include "../Mock/MockAppInitialization.h"
#include "../Mock/MockAppInstallation.h"
#include <catch2/catch_test_macros.hpp>
#include <filesystem>
#include <fstream>
#include <sstream>

// ---------------------------------------------------------------------------
// AppendItemAction
// ---------------------------------------------------------------------------

TEST_CASE("AppendItemAction", "[Actions][AppendItem]")
{
    IOService ioService("cli");
    ConfSerializer confService(ioService);
    JsonSerializer jsonService(ioService);
    std::unique_ptr<DataSerializerInterface> storagePtr = std::make_unique<JsonSerializer>(ioService);
    std::unique_ptr<DataSerializerInterface> configStoragePtr = std::make_unique<ConfSerializer>(ioService);

    MockAppInitialization init(ioService, "_todoos_AppendItemActionTest");
    MockAppInstallation installation(ioService, jsonService, confService, init);
    installation.wipe();
    installation.make();

    EventBus bus;
    CommandRegistry commandList;
    CommandOption commandOption;
    CommandService commandService(commandList, commandOption);
    ConfigRepository configRepository(configStoragePtr.get(), init.getConfigFilePath());
    ConfigRepository cacheRepository(configStoragePtr.get(), init.getCacheFilePath());
    PriorityService priorityService;
    StatusService statusService;

    SECTION("append adds text to end of item value")
    {
        Command command("append", { "aaaa", "appended", "text" }, {}, "append aaaa appended text");
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        ListItemRepository listItemRepository(configService, storagePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, storagePtr.get());
        ListService listService(ioService, configService, listRepository, bus);
        ListName listName = CurrentList(configService).determine(command);

        AppendItemAction action(ioService, commandService, listItemService);
        REQUIRE_NOTHROW(action.execute(command, listName));

        ListItemEntity item = listItemService.find("aaaa", listName);
        std::string value = *item.getValue();
        REQUIRE(value.find("appended text") != std::string::npos);
        REQUIRE(value.rfind("appended text") == value.size() - std::string("appended text").size());

        installation.wipe();
        installation.make();
    }

    SECTION("append with no arguments does not throw")
    {
        Command command("append", {}, {}, "append");
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        ListItemRepository listItemRepository(configService, storagePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, storagePtr.get());
        ListService listService(ioService, configService, listRepository, bus);
        ListName listName = CurrentList(configService).determine(command);

        AppendItemAction action(ioService, commandService, listItemService);
        REQUIRE_NOTHROW(action.execute(command, listName));

        std::vector<ListItemEntity> items = listItemService.get(listName);
        REQUIRE(items.size() == 2);
    }

    SECTION("append with only ID and no text does not throw")
    {
        Command command("append", { "aaaa" }, {}, "append aaaa");
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        ListItemRepository listItemRepository(configService, storagePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, storagePtr.get());
        ListService listService(ioService, configService, listRepository, bus);
        ListName listName = CurrentList(configService).determine(command);

        AppendItemAction action(ioService, commandService, listItemService);
        REQUIRE_NOTHROW(action.execute(command, listName));
    }

    SECTION("append with invalid ID does not throw")
    {
        Command command("append", { "!!!", "some", "text" }, {}, "append !!! some text");
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        ListItemRepository listItemRepository(configService, storagePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, storagePtr.get());
        ListService listService(ioService, configService, listRepository, bus);
        ListName listName = CurrentList(configService).determine(command);

        AppendItemAction action(ioService, commandService, listItemService);
        REQUIRE_NOTHROW(action.execute(command, listName));

        std::vector<ListItemEntity> items = listItemService.get(listName);
        REQUIRE(items.size() == 2);
    }

    SECTION("append with non-existent ID does not throw")
    {
        Command command("append", { "zzzz", "some", "text" }, {}, "append zzzz some text");
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        ListItemRepository listItemRepository(configService, storagePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, storagePtr.get());
        ListService listService(ioService, configService, listRepository, bus);
        ListName listName = CurrentList(configService).determine(command);

        AppendItemAction action(ioService, commandService, listItemService);
        REQUIRE_NOTHROW(action.execute(command, listName));
    }

    SECTION("append with priority option changes item priority")
    {
        std::map<std::string, std::string> options = { { "priority", "optional" } };
        Command command("append", { "aaaa", "extra" }, options, "append aaaa extra -p optional");
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        ListItemRepository listItemRepository(configService, storagePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, storagePtr.get());
        ListService listService(ioService, configService, listRepository, bus);
        ListName listName = CurrentList(configService).determine(command);

        AppendItemAction action(ioService, commandService, listItemService);
        REQUIRE_NOTHROW(action.execute(command, listName));

        ListItemEntity item = listItemService.find("aaaa", listName);
        REQUIRE(*(*item.priority()).getName() == "optional");

        installation.wipe();
        installation.make();
    }

    SECTION("append with status option changes item status")
    {
        std::map<std::string, std::string> options = { { "status", "paused" } };
        Command command("append", { "aaaa", "extra" }, options, "append aaaa extra -s paused");
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        ListItemRepository listItemRepository(configService, storagePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, storagePtr.get());
        ListService listService(ioService, configService, listRepository, bus);
        ListName listName = CurrentList(configService).determine(command);

        AppendItemAction action(ioService, commandService, listItemService);
        REQUIRE_NOTHROW(action.execute(command, listName));

        ListItemEntity item = listItemService.find("aaaa", listName);
        REQUIRE(*(*item.status()).getCommandName() == "paused");

        installation.wipe();
        installation.make();
    }

    SECTION("append with invalid priority option does not throw and leaves priority unchanged")
    {
        std::map<std::string, std::string> options = { { "priority", "notapriority" } };
        Command command("append", { "aaaa", "extra" }, options, "append aaaa extra -p notapriority");
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        ListItemRepository listItemRepository(configService, storagePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, storagePtr.get());
        ListService listService(ioService, configService, listRepository, bus);
        ListName listName = CurrentList(configService).determine(command);

        AppendItemAction action(ioService, commandService, listItemService);
        REQUIRE_NOTHROW(action.execute(command, listName));

        ListItemEntity item = listItemService.find("aaaa", listName);
        REQUIRE(*(*item.priority()).getName() == "normal");

        installation.wipe();
        installation.make();
    }
}

// ---------------------------------------------------------------------------
// PrependItemAction
// ---------------------------------------------------------------------------

TEST_CASE("PrependItemAction", "[Actions][PrependItem]")
{
    IOService ioService("cli");
    ConfSerializer confService(ioService);
    JsonSerializer jsonService(ioService);
    std::unique_ptr<DataSerializerInterface> storagePtr = std::make_unique<JsonSerializer>(ioService);
    std::unique_ptr<DataSerializerInterface> configStoragePtr = std::make_unique<ConfSerializer>(ioService);

    MockAppInitialization init(ioService, "_todoos_PrependItemActionTest");
    MockAppInstallation installation(ioService, jsonService, confService, init);
    installation.wipe();
    installation.make();

    EventBus bus;
    CommandRegistry commandList;
    CommandOption commandOption;
    CommandService commandService(commandList, commandOption);
    ConfigRepository configRepository(configStoragePtr.get(), init.getConfigFilePath());
    ConfigRepository cacheRepository(configStoragePtr.get(), init.getCacheFilePath());
    PriorityService priorityService;
    StatusService statusService;

    SECTION("prepend adds text to beginning of item value")
    {
        Command command("prepend", { "aaaa", "prefix", "text" }, {}, "prepend aaaa prefix text");
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        ListItemRepository listItemRepository(configService, storagePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, storagePtr.get());
        ListService listService(ioService, configService, listRepository, bus);
        ListName listName = CurrentList(configService).determine(command);

        PrependItemAction action(ioService, commandService, listItemService);
        REQUIRE_NOTHROW(action.execute(command, listName));

        ListItemEntity item = listItemService.find("aaaa", listName);
        std::string value = *item.getValue();
        REQUIRE(value.find("prefix text") == 0);

        installation.wipe();
        installation.make();
    }

    SECTION("prepend with no arguments does not throw")
    {
        Command command("prepend", {}, {}, "prepend");
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        ListItemRepository listItemRepository(configService, storagePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, storagePtr.get());
        ListService listService(ioService, configService, listRepository, bus);
        ListName listName = CurrentList(configService).determine(command);

        PrependItemAction action(ioService, commandService, listItemService);
        REQUIRE_NOTHROW(action.execute(command, listName));

        std::vector<ListItemEntity> items = listItemService.get(listName);
        REQUIRE(items.size() == 2);
    }

    SECTION("prepend with only ID does not throw")
    {
        Command command("prepend", { "aaaa" }, {}, "prepend aaaa");
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        ListItemRepository listItemRepository(configService, storagePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, storagePtr.get());
        ListService listService(ioService, configService, listRepository, bus);
        ListName listName = CurrentList(configService).determine(command);

        PrependItemAction action(ioService, commandService, listItemService);
        REQUIRE_NOTHROW(action.execute(command, listName));
    }

    SECTION("prepend with invalid ID does not throw")
    {
        Command command("prepend", { "@#$%", "prefix" }, {}, "prepend @#$% prefix");
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        ListItemRepository listItemRepository(configService, storagePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, storagePtr.get());
        ListService listService(ioService, configService, listRepository, bus);
        ListName listName = CurrentList(configService).determine(command);

        PrependItemAction action(ioService, commandService, listItemService);
        REQUIRE_NOTHROW(action.execute(command, listName));

        std::vector<ListItemEntity> items = listItemService.get(listName);
        REQUIRE(items.size() == 2);
    }

    SECTION("prepend with non-existent ID does not throw")
    {
        Command command("prepend", { "zzzz", "prefix" }, {}, "prepend zzzz prefix");
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        ListItemRepository listItemRepository(configService, storagePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, storagePtr.get());
        ListService listService(ioService, configService, listRepository, bus);
        ListName listName = CurrentList(configService).determine(command);

        PrependItemAction action(ioService, commandService, listItemService);
        REQUIRE_NOTHROW(action.execute(command, listName));
    }

    SECTION("prepend with priority option changes item priority")
    {
        std::map<std::string, std::string> options = { { "priority", "optional" } };
        Command command("prepend", { "aaaa", "note" }, options, "prepend aaaa note -p optional");
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        ListItemRepository listItemRepository(configService, storagePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, storagePtr.get());
        ListService listService(ioService, configService, listRepository, bus);
        ListName listName = CurrentList(configService).determine(command);

        PrependItemAction action(ioService, commandService, listItemService);
        REQUIRE_NOTHROW(action.execute(command, listName));

        ListItemEntity item = listItemService.find("aaaa", listName);
        REQUIRE(*(*item.priority()).getName() == "optional");

        installation.wipe();
        installation.make();
    }

    SECTION("prepend result differs from append result")
    {
        Command appendCmd("append", { "aaaa", "suffix" }, {}, "append aaaa suffix");
        Command prependCmd("prepend", { "bbbb", "prefix" }, {}, "prepend bbbb prefix");
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        ListItemRepository listItemRepository(configService, storagePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, storagePtr.get());
        ListService listService(ioService, configService, listRepository, bus);
        ListName listName = CurrentList(configService).determine(appendCmd);

        AppendItemAction appendAction(ioService, commandService, listItemService);
        REQUIRE_NOTHROW(appendAction.execute(appendCmd, listName));

        PrependItemAction prependAction(ioService, commandService, listItemService);
        REQUIRE_NOTHROW(prependAction.execute(prependCmd, listName));

        ListItemEntity appendedItem = listItemService.find("aaaa", listName);
        std::string appendedValue = *appendedItem.getValue();
        REQUIRE(appendedValue.rfind("suffix") == appendedValue.size() - std::string("suffix").size());

        ListItemEntity prependedItem = listItemService.find("bbbb", listName);
        std::string prependedValue = *prependedItem.getValue();
        REQUIRE(prependedValue.find("prefix") == 0);

        installation.wipe();
        installation.make();
    }
}

// ---------------------------------------------------------------------------
// EditItemAction
// ---------------------------------------------------------------------------

TEST_CASE("EditItemAction", "[Actions][EditItem]")
{
    IOService ioService("cli");
    ConfSerializer confService(ioService);
    JsonSerializer jsonService(ioService);
    std::unique_ptr<DataSerializerInterface> storagePtr = std::make_unique<JsonSerializer>(ioService);
    std::unique_ptr<DataSerializerInterface> configStoragePtr = std::make_unique<ConfSerializer>(ioService);

    MockAppInitialization init(ioService, "_todoos_EditItemActionTest");
    MockAppInstallation installation(ioService, jsonService, confService, init);
    installation.wipe();
    installation.make();

    EventBus bus;
    CommandRegistry commandList;
    CommandOption commandOption;
    CommandService commandService(commandList, commandOption);
    ConfigRepository configRepository(configStoragePtr.get(), init.getConfigFilePath());
    ConfigRepository cacheRepository(configStoragePtr.get(), init.getCacheFilePath());
    PriorityService priorityService;
    StatusService statusService;

    SECTION("edit replaces item value")
    {
        Command command("edit", { "aaaa", "new", "value" }, {}, "edit aaaa new value");
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        ListItemRepository listItemRepository(configService, storagePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, storagePtr.get());
        ListService listService(ioService, configService, listRepository, bus);
        ListName listName = CurrentList(configService).determine(command);

        EditItemAction action(ioService, commandService, listItemService);
        REQUIRE_NOTHROW(action.execute(command, listName));

        ListItemEntity item = listItemService.find("aaaa", listName);
        REQUIRE(*item.getValue() == "new value");

        installation.wipe();
        installation.make();
    }

    SECTION("edit with no arguments does not throw")
    {
        Command command("edit", {}, {}, "edit");
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        ListItemRepository listItemRepository(configService, storagePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, storagePtr.get());
        ListService listService(ioService, configService, listRepository, bus);
        ListName listName = CurrentList(configService).determine(command);

        EditItemAction action(ioService, commandService, listItemService);
        REQUIRE_NOTHROW(action.execute(command, listName));

        std::vector<ListItemEntity> items = listItemService.get(listName);
        REQUIRE(items.size() == 2);
    }

    SECTION("edit with invalid ID does not throw")
    {
        Command command("edit", { "!!!", "new", "value" }, {}, "edit !!! new value");
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        ListItemRepository listItemRepository(configService, storagePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, storagePtr.get());
        ListService listService(ioService, configService, listRepository, bus);
        ListName listName = CurrentList(configService).determine(command);

        EditItemAction action(ioService, commandService, listItemService);
        REQUIRE_NOTHROW(action.execute(command, listName));

        std::vector<ListItemEntity> items = listItemService.get(listName);
        REQUIRE(items.size() == 2);
    }

    SECTION("edit with priority option changes priority")
    {
        std::map<std::string, std::string> options = { { "priority", "critical" } };
        Command command("edit", { "aaaa" }, options, "edit aaaa -p critical");
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        ListItemRepository listItemRepository(configService, storagePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, storagePtr.get());
        ListService listService(ioService, configService, listRepository, bus);
        ListName listName = CurrentList(configService).determine(command);

        EditItemAction action(ioService, commandService, listItemService);
        REQUIRE_NOTHROW(action.execute(command, listName));

        ListItemEntity item = listItemService.find("aaaa", listName);
        REQUIRE(*(*item.priority()).getName() == "critical");

        installation.wipe();
        installation.make();
    }

    SECTION("edit with status option changes status")
    {
        std::map<std::string, std::string> options = { { "status", "completed" } };
        Command command("edit", { "aaaa" }, options, "edit aaaa -s completed");
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        ListItemRepository listItemRepository(configService, storagePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, storagePtr.get());
        ListService listService(ioService, configService, listRepository, bus);
        ListName listName = CurrentList(configService).determine(command);

        EditItemAction action(ioService, commandService, listItemService);
        REQUIRE_NOTHROW(action.execute(command, listName));

        ListItemEntity item = listItemService.find("aaaa", listName);
        REQUIRE(*(*item.status()).getCommandName() == "completed");

        installation.wipe();
        installation.make();
    }

    SECTION("edit with invalid priority option does not throw and leaves priority unchanged")
    {
        std::map<std::string, std::string> options = { { "priority", "bogus" } };
        Command command("edit", { "aaaa", "new", "text" }, options, "edit aaaa new text -p bogus");
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        ListItemRepository listItemRepository(configService, storagePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, storagePtr.get());
        ListService listService(ioService, configService, listRepository, bus);
        ListName listName = CurrentList(configService).determine(command);

        EditItemAction action(ioService, commandService, listItemService);
        REQUIRE_NOTHROW(action.execute(command, listName));

        installation.wipe();
        installation.make();
    }

    SECTION("edit with invalid deadline option does not throw")
    {
        std::map<std::string, std::string> options = { { "deadline", "notadate" } };
        Command command("edit", { "aaaa", "text" }, options, "edit aaaa text --deadline notadate");
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        ListItemRepository listItemRepository(configService, storagePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, storagePtr.get());
        ListService listService(ioService, configService, listRepository, bus);
        ListName listName = CurrentList(configService).determine(command);

        EditItemAction action(ioService, commandService, listItemService);
        REQUIRE_NOTHROW(action.execute(command, listName));
    }

    SECTION("edit with non-existent ID does not throw")
    {
        Command command("edit", { "zzzz", "new", "value" }, {}, "edit zzzz new value");
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        ListItemRepository listItemRepository(configService, storagePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, storagePtr.get());
        ListService listService(ioService, configService, listRepository, bus);
        ListName listName = CurrentList(configService).determine(command);

        EditItemAction action(ioService, commandService, listItemService);
        REQUIRE_NOTHROW(action.execute(command, listName));
    }

    SECTION("edit does not alter item count")
    {
        Command command("edit", { "aaaa", "updated", "value" }, {}, "edit aaaa updated value");
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        ListItemRepository listItemRepository(configService, storagePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, storagePtr.get());
        ListService listService(ioService, configService, listRepository, bus);
        ListName listName = CurrentList(configService).determine(command);

        EditItemAction action(ioService, commandService, listItemService);
        REQUIRE_NOTHROW(action.execute(command, listName));

        std::vector<ListItemEntity> items = listItemService.get(listName);
        REQUIRE(items.size() == 2);

        installation.wipe();
        installation.make();
    }
}

// ---------------------------------------------------------------------------
// DeadlineItemAction
// ---------------------------------------------------------------------------

TEST_CASE("DeadlineItemAction", "[Actions][DeadlineItem]")
{
    IOService ioService("cli");
    ConfSerializer confService(ioService);
    JsonSerializer jsonService(ioService);
    std::unique_ptr<DataSerializerInterface> storagePtr = std::make_unique<JsonSerializer>(ioService);
    std::unique_ptr<DataSerializerInterface> configStoragePtr = std::make_unique<ConfSerializer>(ioService);

    MockAppInitialization init(ioService, "_todoos_DeadlineItemActionTest");
    MockAppInstallation installation(ioService, jsonService, confService, init);
    installation.wipe();
    installation.make();

    EventBus bus;
    CommandRegistry commandList;
    CommandOption commandOption;
    CommandService commandService(commandList, commandOption);
    ConfigRepository configRepository(configStoragePtr.get(), init.getConfigFilePath());
    ConfigRepository cacheRepository(configStoragePtr.get(), init.getCacheFilePath());
    PriorityService priorityService;
    StatusService statusService;

    SECTION("deadline sets due date on item")
    {
        Command command("deadline", { "2031.01.15", "aaaa" }, {}, "deadline 2031.01.15 aaaa");
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        ListItemRepository listItemRepository(configService, storagePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, storagePtr.get());
        ListService listService(ioService, configService, listRepository, bus);
        ListName listName = CurrentList(configService).determine(command);

        DeadlineItemAction action(ioService, commandService, listItemService);
        REQUIRE_NOTHROW(action.execute(command, listName));

        ListItemEntity item = listItemService.find("aaaa", listName);
        REQUIRE(*item.getDueAt() > 0);

        installation.wipe();
        installation.make();
    }

    SECTION("deadline with no arguments does not throw")
    {
        Command command("deadline", {}, {}, "deadline");
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        ListItemRepository listItemRepository(configService, storagePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, storagePtr.get());
        ListService listService(ioService, configService, listRepository, bus);
        ListName listName = CurrentList(configService).determine(command);

        DeadlineItemAction action(ioService, commandService, listItemService);
        REQUIRE_NOTHROW(action.execute(command, listName));
    }

    SECTION("deadline with only date and no ID does not throw")
    {
        Command command("deadline", { "2031.01.15" }, {}, "deadline 2031.01.15");
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        ListItemRepository listItemRepository(configService, storagePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, storagePtr.get());
        ListService listService(ioService, configService, listRepository, bus);
        ListName listName = CurrentList(configService).determine(command);

        DeadlineItemAction action(ioService, commandService, listItemService);
        REQUIRE_NOTHROW(action.execute(command, listName));
    }

    SECTION("deadline with invalid ID does not throw")
    {
        Command command("deadline", { "2031.01.15", "!!!" }, {}, "deadline 2031.01.15 !!!");
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        ListItemRepository listItemRepository(configService, storagePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, storagePtr.get());
        ListService listService(ioService, configService, listRepository, bus);
        ListName listName = CurrentList(configService).determine(command);

        DeadlineItemAction action(ioService, commandService, listItemService);
        REQUIRE_NOTHROW(action.execute(command, listName));

        ListItemEntity item = listItemService.find("aaaa", listName);
        REQUIRE(*item.getDueAt() == 0);
    }

    SECTION("deadline with multiple IDs sets all deadlines")
    {
        Command command("deadline", { "2031.06.01", "aaaa", "bbbb" }, {}, "deadline 2031.06.01 aaaa bbbb");
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        ListItemRepository listItemRepository(configService, storagePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, storagePtr.get());
        ListService listService(ioService, configService, listRepository, bus);
        ListName listName = CurrentList(configService).determine(command);

        DeadlineItemAction action(ioService, commandService, listItemService);
        REQUIRE_NOTHROW(action.execute(command, listName));

        ListItemEntity itemA = listItemService.find("aaaa", listName);
        ListItemEntity itemB = listItemService.find("bbbb", listName);
        REQUIRE(*itemA.getDueAt() > 0);
        REQUIRE(*itemB.getDueAt() > 0);

        installation.wipe();
        installation.make();
    }

    SECTION("deadline with duplicate IDs deduplicates and sets deadline once")
    {
        Command command("deadline", { "2031.06.01", "aaaa", "aaaa" }, {}, "deadline 2031.06.01 aaaa aaaa");
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        ListItemRepository listItemRepository(configService, storagePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, storagePtr.get());
        ListService listService(ioService, configService, listRepository, bus);
        ListName listName = CurrentList(configService).determine(command);

        DeadlineItemAction action(ioService, commandService, listItemService);
        REQUIRE_NOTHROW(action.execute(command, listName));

        ListItemEntity item = listItemService.find("aaaa", listName);
        REQUIRE(*item.getDueAt() > 0);

        installation.wipe();
        installation.make();
    }

    SECTION("deadline with non-existent ID does not throw")
    {
        Command command("deadline", { "2031.06.01", "zzzz" }, {}, "deadline 2031.06.01 zzzz");
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        ListItemRepository listItemRepository(configService, storagePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        ListRepository listRepository(configService, storagePtr.get());
        ListService listService(ioService, configService, listRepository, bus);
        ListName listName = CurrentList(configService).determine(command);

        DeadlineItemAction action(ioService, commandService, listItemService);
        REQUIRE_NOTHROW(action.execute(command, listName));
    }
}

// ---------------------------------------------------------------------------
// CopyItemAction
// ---------------------------------------------------------------------------

TEST_CASE("CopyItemAction", "[Actions][CopyItem]")
{
    IOService ioService("cli");
    ConfSerializer confService(ioService);
    JsonSerializer jsonService(ioService);
    std::unique_ptr<DataSerializerInterface> storagePtr = std::make_unique<JsonSerializer>(ioService);
    std::unique_ptr<DataSerializerInterface> configStoragePtr = std::make_unique<ConfSerializer>(ioService);

    MockAppInitialization init(ioService, "_todoos_CopyItemActionTest");
    MockAppInstallation installation(ioService, jsonService, confService, init);
    installation.wipe();
    installation.make();

    EventBus bus;
    ConfigRepository configRepository(configStoragePtr.get(), init.getConfigFilePath());
    ConfigRepository cacheRepository(configStoragePtr.get(), init.getCacheFilePath());
    PriorityService priorityService;
    StatusService statusService;

    SECTION("copy moves item to target list while keeping it in source")
    {
        std::map<std::string, std::string> forceOpt = { { "force", "" }, { "to", "tempList2Name" } };
        Command command("copy", { "aaaa" }, forceOpt, "copy aaaa --to tempList2Name --force");
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        ListItemRepository listItemRepository(configService, storagePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        std::unique_ptr<DataSerializerInterface> listStoragePtr = std::make_unique<JsonSerializer>(ioService);
        ListRepository listRepository(configService, listStoragePtr.get());
        ListService listService(ioService, configService, listRepository, bus);
        ListName listName = CurrentList(configService).determine(command);
        ListName targetListName = listService.createListName("tempList2Name");

        CopyItemAction action(ioService, listService, listItemService);
        REQUIRE_NOTHROW(action.execute(command, listName));

        std::vector<ListItemEntity> sourceItems = listItemService.get(listName);
        REQUIRE(sourceItems.size() == 2);

        std::vector<ListItemEntity> targetItems = listItemService.get(targetListName);
        bool found = false;
        for (const auto& item : targetItems) {
            if (*item.getId() == "aaaa") {
                found = true;
                break;
            }
        }
        REQUIRE(found);

        installation.wipe();
        installation.make();
    }

    SECTION("copy with no arguments does not throw")
    {
        Command command("copy", {}, {}, "copy");
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        ListItemRepository listItemRepository(configService, storagePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        std::unique_ptr<DataSerializerInterface> listStoragePtr = std::make_unique<JsonSerializer>(ioService);
        ListRepository listRepository(configService, listStoragePtr.get());
        ListService listService(ioService, configService, listRepository, bus);
        ListName listName = CurrentList(configService).determine(command);

        CopyItemAction action(ioService, listService, listItemService);
        REQUIRE_NOTHROW(action.execute(command, listName));
    }

    SECTION("copy with --to but no ID does not throw")
    {
        Command command("copy", {}, { { "to", "tempList2Name" } }, "copy --to tempList2Name");
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        ListItemRepository listItemRepository(configService, storagePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        std::unique_ptr<DataSerializerInterface> listStoragePtr = std::make_unique<JsonSerializer>(ioService);
        ListRepository listRepository(configService, listStoragePtr.get());
        ListService listService(ioService, configService, listRepository, bus);
        ListName listName = CurrentList(configService).determine(command);

        CopyItemAction action(ioService, listService, listItemService);
        REQUIRE_NOTHROW(action.execute(command, listName));
    }

    SECTION("copy with force option overwrites existing item")
    {
        std::map<std::string, std::string> options = { { "force", "" }, { "to", "tempList2Name" } };
        Command command("copy", { "aaaa" }, options, "copy aaaa --to tempList2Name --force");
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        ListItemRepository listItemRepository(configService, storagePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        std::unique_ptr<DataSerializerInterface> listStoragePtr = std::make_unique<JsonSerializer>(ioService);
        ListRepository listRepository(configService, listStoragePtr.get());
        ListService listService(ioService, configService, listRepository, bus);
        ListName listName = CurrentList(configService).determine(command);

        CopyItemAction action(ioService, listService, listItemService);
        REQUIRE_NOTHROW(action.execute(command, listName));

        ListName targetListName = listService.createListName("tempList2Name");
        bool found = false;
        for (const auto& item : listItemService.get(targetListName)) {
            if (*item.getId() == "aaaa") {
                found = true;
                break;
            }
        }
        REQUIRE(found);

        installation.wipe();
        installation.make();
    }

    SECTION("copy with non-existent source ID does not throw")
    {
        Command command("copy", { "zzzz" }, { { "to", "tempList2Name" } }, "copy zzzz --to tempList2Name");
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        ListItemRepository listItemRepository(configService, storagePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        std::unique_ptr<DataSerializerInterface> listStoragePtr = std::make_unique<JsonSerializer>(ioService);
        ListRepository listRepository(configService, listStoragePtr.get());
        ListService listService(ioService, configService, listRepository, bus);
        ListName listName = CurrentList(configService).determine(command);

        CopyItemAction action(ioService, listService, listItemService);
        REQUIRE_NOTHROW(action.execute(command, listName));
    }

    SECTION("copy copies the item description to the target list")
    {
        Command command("copy", { "aaaa" }, { { "to", "tempList2Name" } }, "copy aaaa --to tempList2Name");
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        ListItemRepository listItemRepository(configService, storagePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        std::unique_ptr<DataSerializerInterface> listStoragePtr = std::make_unique<JsonSerializer>(ioService);
        ListRepository listRepository(configService, listStoragePtr.get());
        ListService listService(ioService, configService, listRepository, bus);
        ListName listName = CurrentList(configService).determine(command);
        ListName targetListName = listService.createListName("tempList2Name");

        std::filesystem::path sourcePath = descriptionRepository.getFilePath("aaaa", listName);
        std::filesystem::create_directories(sourcePath.parent_path());
        std::ofstream(sourcePath) << "Some description.\n";

        CopyItemAction action(ioService, listService, listItemService);
        REQUIRE(action.execute(command, listName) == "tempList2Name");

        REQUIRE(descriptionRepository.exists("aaaa", listName));
        REQUIRE(descriptionRepository.exists("aaaa", targetListName));
        std::ifstream copiedFile(descriptionRepository.getFilePath("aaaa", targetListName));
        std::ostringstream copiedContent;
        copiedContent << copiedFile.rdbuf();
        REQUIRE(copiedContent.str() == "Some description.\n");
        REQUIRE(*listItemService.find("aaaa", targetListName).hasDescription());

        installation.wipe();
        installation.make();
    }

    SECTION("copy of an item without description does not create one in the target list")
    {
        Command command("copy", { "aaaa" }, { { "to", "tempList2Name" } }, "copy aaaa --to tempList2Name");
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        ListItemRepository listItemRepository(configService, storagePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        std::unique_ptr<DataSerializerInterface> listStoragePtr = std::make_unique<JsonSerializer>(ioService);
        ListRepository listRepository(configService, listStoragePtr.get());
        ListService listService(ioService, configService, listRepository, bus);
        ListName listName = CurrentList(configService).determine(command);
        ListName targetListName = listService.createListName("tempList2Name");

        CopyItemAction action(ioService, listService, listItemService);
        REQUIRE(action.execute(command, listName) == "tempList2Name");

        REQUIRE(listItemService.get(targetListName).size() == 3);
        REQUIRE_FALSE(descriptionRepository.exists("aaaa", targetListName));

        installation.wipe();
        installation.make();
    }

    SECTION("copy overwriting an item removes the target description when the source has none")
    {
        std::map<std::string, std::string> forceOpt = { { "force", "" }, { "to", "tempList2Name" } };
        Command command("copy", { "aaaa" }, forceOpt, "copy aaaa --to tempList2Name --force");
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        ListItemRepository listItemRepository(configService, storagePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        std::unique_ptr<DataSerializerInterface> listStoragePtr = std::make_unique<JsonSerializer>(ioService);
        ListRepository listRepository(configService, listStoragePtr.get());
        ListService listService(ioService, configService, listRepository, bus);
        ListName listName = CurrentList(configService).determine(command);
        ListName targetListName = listService.createListName("tempList2Name");

        // target list already has an item aaaa with its own description, source aaaa has none
        listItemService.copy("aaaa", listName, targetListName);
        std::filesystem::path targetPath = descriptionRepository.getFilePath("aaaa", targetListName);
        std::filesystem::create_directories(targetPath.parent_path());
        std::ofstream(targetPath) << "Stale description.\n";

        CopyItemAction action(ioService, listService, listItemService);
        REQUIRE(action.execute(command, listName) == "tempList2Name");

        REQUIRE_FALSE(descriptionRepository.exists("aaaa", targetListName));
        REQUIRE_FALSE(*listItemService.find("aaaa", targetListName).hasDescription());

        installation.wipe();
        installation.make();
    }

    SECTION("copy of several items only copies the existing descriptions")
    {
        Command command("copy", { "aaaa", "bbbb" }, { { "to", "tempList2Name" } }, "copy aaaa bbbb --to tempList2Name");
        ConfigService configService(ioService, init, configRepository, cacheRepository);
        ListItemRepository listItemRepository(configService, storagePtr.get(), priorityService, statusService);
        DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

        ListItemService listItemService(
            ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
        std::unique_ptr<DataSerializerInterface> listStoragePtr = std::make_unique<JsonSerializer>(ioService);
        ListRepository listRepository(configService, listStoragePtr.get());
        ListService listService(ioService, configService, listRepository, bus);
        ListName listName = CurrentList(configService).determine(command);
        ListName targetListName = listService.createListName("tempList2Name");

        std::filesystem::path sourcePath = descriptionRepository.getFilePath("bbbb", listName);
        std::filesystem::create_directories(sourcePath.parent_path());
        std::ofstream(sourcePath) << "Description of bbbb.\n";

        CopyItemAction action(ioService, listService, listItemService);
        REQUIRE(action.execute(command, listName) == "tempList2Name");

        REQUIRE_FALSE(descriptionRepository.exists("aaaa", targetListName));
        REQUIRE(descriptionRepository.exists("bbbb", listName));
        REQUIRE(descriptionRepository.exists("bbbb", targetListName));

        installation.wipe();
        installation.make();
    }
}

// ---------------------------------------------------------------------------
// SetTypeAction
// ---------------------------------------------------------------------------

TEST_CASE("SetTypeAction", "[Actions][SetType]")
{
    IOService ioService("cli");
    ConfSerializer confService(ioService);
    JsonSerializer jsonService(ioService);
    std::unique_ptr<DataSerializerInterface> storagePtr = std::make_unique<JsonSerializer>(ioService);
    std::unique_ptr<DataSerializerInterface> configStoragePtr = std::make_unique<ConfSerializer>(ioService);

    MockAppInitialization init(ioService, "_todoos_SetTypeActionTest");
    MockAppInstallation installation(ioService, jsonService, confService, init);
    installation.wipe();
    installation.make();

    ConfigRepository configRepository(configStoragePtr.get(), init.getConfigFilePath());
    ConfigRepository cacheRepository(configStoragePtr.get(), init.getCacheFilePath());
    PriorityService priorityService;
    StatusService statusService;
    ConfigService configService(ioService, init, configRepository, cacheRepository);
    ListItemRepository listItemRepository(configService, storagePtr.get(), priorityService, statusService);
    DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());
    ListItemService listItemService(
        ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
    Command emptyCommand("", {}, {}, "");
    ListName listName = CurrentList(configService).determine(emptyCommand);
    SetTypeAction action(ioService, listItemService);

    const time_t aaaaBefore = *listItemService.find("aaaa", listName).getUpdatedAt();
    const time_t bbbbBefore = *listItemService.find("bbbb", listName).getUpdatedAt();

    SECTION("set {type} --to {ids} updates every item: --to takes the first id, the others follow it")
    {
        Command command("set", { "bug", "bbbb" }, { { "to", "aaaa" } }, "set bug --to aaaa bbbb");
        REQUIRE_NOTHROW(action.execute(command, listName));
        REQUIRE(*listItemService.find("aaaa", listName).getUpdatedAt() > aaaaBefore);
        REQUIRE(*listItemService.find("bbbb", listName).getUpdatedAt() > bbbbBefore);
        REQUIRE(listItemService.find("aaaa", listName).getTypeSlug() == "bug");
        REQUIRE(listItemService.find("bbbb", listName).getTypeSlug() == "bug");
    }

    SECTION("set {type} --to {id} -a gives the type to the children too; without -a they keep theirs")
    {
        listItemService.attach("bbbb", "aaaa", listName);

        Command alone("set", { "feature" }, { { "to", "aaaa" } }, "set feature --to aaaa");
        action.execute(alone, listName);
        REQUIRE(listItemService.find("aaaa", listName).getTypeSlug() == "feature");
        REQUIRE(listItemService.find("bbbb", listName).getTypeSlug() == TypeService::DEFAULT_SLUG);

        // the parent already has the type: its children still follow
        Command attached("set", { "feature" }, { { "to", "aaaa" }, { "attached", "" } }, "set feature --to aaaa -a");
        action.execute(attached, listName);
        REQUIRE(listItemService.find("bbbb", listName).getTypeSlug() == "feature");

        // a child listed next to its parent is handled once
        Command both("set", { "bug", "bbbb" }, { { "to", "aaaa" }, { "attached", "" } }, "set bug --to aaaa bbbb -a");
        action.execute(both, listName);
        REQUIRE(listItemService.find("aaaa", listName).getTypeSlug() == "bug");
        REQUIRE(listItemService.find("bbbb", listName).getTypeSlug() == "bug");
    }

    SECTION("a removed type can't be set any more; the items that have it keep it")
    {
        Command set("set", { "chore" }, { { "to", "aaaa" } }, "set chore --to aaaa");
        action.execute(set, listName);
        listItemService.type().remove("chore");

        Command again("set", { "chore" }, { { "to", "bbbb" } }, "set chore --to bbbb");
        action.execute(again, listName);
        REQUIRE(listItemService.find("bbbb", listName).getTypeSlug() == TypeService::DEFAULT_SLUG);
        REQUIRE(listItemService.find("aaaa", listName).getTypeSlug() == "chore");
    }

    SECTION("without --to, nothing changes: set {type} {ids} is refused")
    {
        Command command("set", { "feature", "aaaa", "bbbb" }, {}, "set feature aaaa bbbb");
        REQUIRE_NOTHROW(action.execute(command, listName));
        REQUIRE(*listItemService.find("aaaa", listName).getUpdatedAt() == aaaaBefore);
        REQUIRE(*listItemService.find("bbbb", listName).getUpdatedAt() == bbbbBefore);
    }

    SECTION("an unknown type, or no id, changes nothing")
    {
        Command unknownType("set", { "task" }, { { "to", "aaaa" } }, "set task --to aaaa");
        REQUIRE_NOTHROW(action.execute(unknownType, listName));
        Command noId("set", { "bug" }, { { "to", "" } }, "set bug --to");
        REQUIRE_NOTHROW(action.execute(noId, listName));
        Command nothing("set", {}, {}, "set");
        REQUIRE_NOTHROW(action.execute(nothing, listName));
        REQUIRE(*listItemService.find("aaaa", listName).getUpdatedAt() == aaaaBefore);
    }

    installation.wipe();
}

// ---------------------------------------------------------------------------
// -T/--type on edit / append / prepend
// ---------------------------------------------------------------------------

TEST_CASE("Type option on edit, append and prepend", "[Actions][Type]")
{
    IOService ioService("cli");
    ConfSerializer confService(ioService);
    JsonSerializer jsonService(ioService);
    std::unique_ptr<DataSerializerInterface> storagePtr = std::make_unique<JsonSerializer>(ioService);
    std::unique_ptr<DataSerializerInterface> configStoragePtr = std::make_unique<ConfSerializer>(ioService);

    MockAppInitialization init(ioService, "_todoos_TypeOptionActionTest");
    MockAppInstallation installation(ioService, jsonService, confService, init);
    installation.wipe();
    installation.make();

    CommandRegistry commandList;
    CommandOption commandOption;
    CommandService commandService(commandList, commandOption);
    ConfigRepository configRepository(configStoragePtr.get(), init.getConfigFilePath());
    ConfigRepository cacheRepository(configStoragePtr.get(), init.getCacheFilePath());
    PriorityService priorityService;
    StatusService statusService;
    ConfigService configService(ioService, init, configRepository, cacheRepository);
    ListItemRepository listItemRepository(configService, storagePtr.get(), priorityService, statusService);
    DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());
    ListItemService listItemService(
        ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
    Command emptyCommand("", {}, {}, "");
    ListName listName = CurrentList(configService).determine(emptyCommand);
    const std::string aaaaValue = *listItemService.find("aaaa", listName).getValue();

    SECTION("edit {id} {value} -T {type} changes the value and the type")
    {
        Command command("edit", { "aaaa", "new", "value" }, { { "type", "bug" } }, "edit aaaa new value -T bug");
        EditItemAction(ioService, commandService, listItemService).execute(command, listName);
        ListItemEntity item = listItemService.find("aaaa", listName);
        REQUIRE(*item.getValue() == "new value");
        REQUIRE(item.getTypeSlug() == "bug");
    }

    SECTION("edit {id} -T {type} alone changes only the type, and the same type again is not an error")
    {
        Command command("edit", { "aaaa" }, { { "type", "feature" } }, "edit aaaa -T feature");
        EditItemAction(ioService, commandService, listItemService).execute(command, listName);
        REQUIRE(listItemService.find("aaaa", listName).getTypeSlug() == "feature");
        REQUIRE(*listItemService.find("aaaa", listName).getValue() == aaaaValue);

        Command again("edit", { "aaaa", "other" }, { { "type", "feature" } }, "edit aaaa other -T feature");
        EditItemAction(ioService, commandService, listItemService).execute(again, listName);
        REQUIRE(*listItemService.find("aaaa", listName).getValue() == "other");
    }

    SECTION("append / prepend {id} {value} -T {type} change the value and the type")
    {
        Command append("append", { "aaaa", "end" }, { { "type", "chore" } }, "append aaaa end -T chore");
        AppendItemAction(ioService, commandService, listItemService).execute(append, listName);
        REQUIRE(*listItemService.find("aaaa", listName).getValue() == aaaaValue + " end");
        REQUIRE(listItemService.find("aaaa", listName).getTypeSlug() == "chore");

        Command prepend("prepend", { "aaaa", "start" }, { { "type", "quick" } }, "prepend aaaa start -T quick");
        PrependItemAction(ioService, commandService, listItemService).execute(prepend, listName);
        REQUIRE(*listItemService.find("aaaa", listName).getValue() == "start " + aaaaValue + " end");
        REQUIRE(listItemService.find("aaaa", listName).getTypeSlug() == "quick");
    }

    SECTION("an unknown type changes nothing")
    {
        Command edit("edit", { "aaaa", "new" }, { { "type", "task" } }, "edit aaaa new -T task");
        EditItemAction(ioService, commandService, listItemService).execute(edit, listName);
        Command append("append", { "aaaa", "end" }, { { "type", "task" } }, "append aaaa end -T task");
        AppendItemAction(ioService, commandService, listItemService).execute(append, listName);
        Command prepend("prepend", { "aaaa", "start" }, { { "type", "task" } }, "prepend aaaa start -T task");
        PrependItemAction(ioService, commandService, listItemService).execute(prepend, listName);

        ListItemEntity item = listItemService.find("aaaa", listName);
        REQUIRE(*item.getValue() == aaaaValue);
        REQUIRE(item.getTypeSlug() == TypeService::DEFAULT_SLUG);
    }

    installation.wipe();
}

// ---------------------------------------------------------------------------
// type list / add / remove
// ---------------------------------------------------------------------------

TEST_CASE("TypeUseCase", "[UseCase][Type]")
{
    IOService ioService("cli");
    ConfSerializer confService(ioService);
    JsonSerializer jsonService(ioService);
    std::unique_ptr<DataSerializerInterface> storagePtr = std::make_unique<JsonSerializer>(ioService);
    std::unique_ptr<DataSerializerInterface> configStoragePtr = std::make_unique<ConfSerializer>(ioService);

    MockAppInitialization init(ioService, "_todoos_TypeUseCaseTest");
    MockAppInstallation installation(ioService, jsonService, confService, init);
    installation.wipe();
    installation.make();

    ConfigRepository configRepository(configStoragePtr.get(), init.getConfigFilePath());
    ConfigRepository cacheRepository(configStoragePtr.get(), init.getCacheFilePath());
    PriorityService priorityService;
    StatusService statusService;
    ConfigService configService(ioService, init, configRepository, cacheRepository);
    ListItemRepository listItemRepository(configService, storagePtr.get(), priorityService, statusService);
    DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());
    ListItemService listItemService(
        ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
    TypeUseCase useCase(ioService, listItemService);

    SECTION("type / type list show the types; the catalogue lives in the data directory, next to list.json")
    {
        Command list("type", {}, {}, "type");
        REQUIRE_NOTHROW(useCase.execute(list));
        REQUIRE(configService.getTypesFilePath().parent_path() == configService.getAppDirPath());
        REQUIRE(configService.getTypesFilePath().filename() == ".types.json");
        REQUIRE(std::filesystem::exists(configService.getTypesFilePath()));
    }

    SECTION("type add {slug} {color} {name...}: the name can have spaces")
    {
        Command add(
            "type", { "add", "ops", "magenta", "Run", "and", "operate" }, {}, "type add ops magenta Run and operate");
        useCase.execute(add);
        REQUIRE(listItemService.type().isSlugValid("ops"));
        REQUIRE(listItemService.type().find("ops").getName() == "Run and operate");
    }

    SECTION("type add without a color, with a wrong one, or an unknown action: nothing added")
    {
        Command noColor("type", { "add", "ops" }, {}, "type add ops");
        useCase.execute(noColor);
        Command badColor("type", { "add", "ops", "orange" }, {}, "type add ops orange");
        useCase.execute(badColor);
        Command unknown("type", { "rename", "ops" }, {}, "type rename ops");
        useCase.execute(unknown);
        REQUIRE_FALSE(listItemService.type().isSlugValid("ops"));
    }

    SECTION("type remove {slug}: the type can't be given any more")
    {
        Command remove("type", { "remove", "external" }, {}, "type remove external");
        useCase.execute(remove);
        REQUIRE_FALSE(listItemService.type().isSlugValid("external"));
        Command removeDefault("type", { "remove", "default" }, {}, "type remove default");
        REQUIRE_NOTHROW(useCase.execute(removeDefault));
        REQUIRE(listItemService.type().isSlugValid("default"));
    }

    installation.wipe();
}
