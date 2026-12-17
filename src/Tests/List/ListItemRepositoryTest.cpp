#include "../../FileDataStorageRepositories/ListItemRepository.h"
#include "../../IOService/IOService.h"
#include "../../List/CurrentList.h"
#include "../../List/ListService.h"
#include "../../Serializers/ConfSerializer.h"
#include "../../Serializers/JsonSerializer.h"
#include "../Mock/MockAppInitialization.h"
#include "../Mock/MockAppInstallation.h"
#include <catch2/catch_test_macros.hpp>
#include <filesystem>
#include <fstream>
#include <iostream>

TEST_CASE("ListItemRepositoryTest", "[ListItemRepository]")
{
    // Create mock objects
    IOService ioService("cli");
    ConfSerializer confService = ConfSerializer(ioService);
    JsonSerializer jsonService = JsonSerializer(ioService);
    std::unique_ptr<DataSerializerInterface> fileDataStorageServicePtr = std::make_unique<JsonSerializer>(ioService);
    std::unique_ptr<DataSerializerInterface> fileDataConfigStorageServicePtr =
        std::make_unique<ConfSerializer>(ioService);
    MockAppInitialization init(ioService, "_todoos_ListItemRepositoryTest");
    MockAppInstallation installation(ioService, jsonService, confService, init);
    std::string tempListName = "tempListName";
    std::string tempList2Name = "tempList2Name";
    installation.make();
    Command command = Command("", {}, {}, "");
    ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
    ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
    ConfigService configService(ioService, init, configRepository, cacheRepository);
    PriorityService priorityService = PriorityService();
    StatusService statusService = StatusService();
    ListItemRepository listItemRepository(
        configService, fileDataStorageServicePtr.get(), priorityService, statusService);
    ListRepository listRepository(configService, fileDataStorageServicePtr.get());
    EventBus bus = EventBus();
    ListService listService(ioService, configService, listRepository, bus);
    ListName listName = CurrentList(configService).determine(command);

    SECTION("Test get method")
    {
        std::vector<ListItemEntity> results = listItemRepository.get(listName);

        REQUIRE(!results.empty());
        REQUIRE(results.size() == 2);
        REQUIRE(*results[0].getId() == "aaaa");
        REQUIRE(*results[0].getValue() == "test 1");
        REQUIRE(*(*results[0].priority()).getName() == "normal");
        REQUIRE(*(*results[0].status()).getCommandName() == "queued");
        REQUIRE(*results[0].getCreatedAt() == 1712487259);
        REQUIRE(*results[0].getUpdatedAt() == 1712487259);
        REQUIRE(*results[1].getId() == "bbbb");
        REQUIRE(*results[1].getValue() == "test 2");
        REQUIRE(*(*results[1].priority()).getName() == "minor");
        REQUIRE(*(*results[1].status()).getCommandName() == "started");
        REQUIRE(*results[1].getCreatedAt() == 1712487272);
        REQUIRE(*results[1].getUpdatedAt() == 1712487272);
    }

    SECTION("Test find method")
    {
        // Call the get method
        const std::string id = "aaaa";
        const std::string value = "test 1";
        const std::string priority = "normal";
        const std::string status = "queued";
        const std::time_t createdAt = 1712487259;
        const std::time_t updatedAt = 1712487259;

        ListItemEntity result = listItemRepository.find(id, listName);

        REQUIRE(*result.getId() == id);
        REQUIRE(*result.getValue() == value);
        REQUIRE(*(*result.priority()).getName() == priority);
        REQUIRE(*(*result.status()).getCommandName() == status);
        REQUIRE(*result.getCreatedAt() == createdAt);
        REQUIRE(*result.getUpdatedAt() == updatedAt);
    }

    SECTION("Test update method")
    {
        std::string id = "aaaa";
        const std::string value = "test 1";

        ListItemEntity oldItem = listItemRepository.find(id, listName);

        const std::string newValue = "test 1 updated";
        const std::string newPriority = "minor";
        const std::string newStatus = "triaged";
        const std::time_t newCreatedAt = 1712487260;
        const std::time_t newUpdatedAt = 1712487260;

        ListItemEntity newItem(listName);
        newItem.setId(id);
        newItem.setValue(newValue);
        newItem.setPriority(priorityService.getPriorityFromName(newPriority));
        newItem.setStatus(statusService.getStatusFromName(newStatus));

        listItemRepository.update(id, listName, newItem);

        ListItemEntity result = listItemRepository.find(id, listName);
        REQUIRE(*result.getId() == id);
        REQUIRE(*result.getValue() == newValue);
        REQUIRE(*(*result.priority()).getName() == newPriority);
        REQUIRE(*(*result.status()).getCommandName() == newStatus);

        listItemRepository.update(id, listName, oldItem);

        ListItemEntity newItem2 = listItemRepository.find(id, listName);
        newItem2.setPriority(priorityService.getPriorityFromName(newPriority));
        newItem2.setStatus(statusService.getStatusFromName(newStatus));
        listItemRepository.update(id, listName, newItem2);

        ListItemEntity result2 = listItemRepository.find(id, listName);
        REQUIRE(*result2.getId() == id);
        REQUIRE(*result2.getValue() == "test 1");
        REQUIRE(*(*result2.priority()).getName() == newPriority);
        REQUIRE(*(*result2.status()).getCommandName() == newStatus);

        listItemRepository.update(id, listName, oldItem);
    }

    SECTION("Test create & delete method")
    {
        const std::string id = "cccc";
        const std::string newValue = "test 3";
        const std::string newPriority = "minor";
        const std::string newStatus = "triaged";
        const std::time_t newCreatedAt = 1712487260;
        const std::time_t newUpdatedAt = 1712487260;

        ListItemEntity newItem(listName);
        newItem.setId(id);
        newItem.setValue(newValue);
        newItem.setPriority(priorityService.getPriorityFromName(newPriority));
        newItem.setStatus(statusService.getStatusFromName(newStatus));
        newItem.setCreatedAt(newCreatedAt);
        newItem.setUpdatedAt(newUpdatedAt);

        listItemRepository.create(newItem, listName);

        ListItemEntity result = listItemRepository.find(id, listName);
        REQUIRE(*result.getId() == id);
        REQUIRE(*result.getValue() == newValue);
        REQUIRE(*(*result.priority()).getName() == newPriority);
        REQUIRE(*(*result.status()).getCommandName() == newStatus);
        REQUIRE(*result.getCreatedAt() == newCreatedAt);
        REQUIRE(*result.getUpdatedAt() == newUpdatedAt);

        listItemRepository.remove(id, listName);

        std::vector<ListItemEntity> results = listItemRepository.get(listName);

        REQUIRE(!results.empty());
        REQUIRE(results.size() == 2);
        REQUIRE(*results[0].getId() == "aaaa");
        REQUIRE(*results[0].getValue() == "test 1");
        REQUIRE(*(*results[0].priority()).getName() == "normal");
        REQUIRE(*(*results[0].status()).getCommandName() == "queued");
        REQUIRE(*results[0].getCreatedAt() == 1712487259);
        REQUIRE(*results[0].getUpdatedAt() == 1712487259);
        REQUIRE(*results[1].getId() == "bbbb");
        REQUIRE(*results[1].getValue() == "test 2");
        REQUIRE(*(*results[1].priority()).getName() == "minor");
        REQUIRE(*(*results[1].status()).getCommandName() == "started");
        REQUIRE(*results[1].getCreatedAt() == 1712487272);
        REQUIRE(*results[1].getUpdatedAt() == 1712487272);
    }

    SECTION("parent_id is stored and read back")
    {
        ListItemEntity child = listItemRepository.find("bbbb", listName);
        child.setParentId("aaaa");
        REQUIRE(listItemRepository.update("bbbb", listName, child));
        REQUIRE(*listItemRepository.find("bbbb", listName).getParentId() == "aaaa");
        REQUIRE(*listItemRepository.find("aaaa", listName).getParentId() == "");

        installation.wipe();
        installation.make();
    }

    SECTION("hasRowsOfSize: detects rows without the parent_id column, then without the type column")
    {
        REQUIRE_FALSE(listItemRepository.hasRowsOfSize(listName, ListItemEntity::ROW_SIZE_WITHOUT_PARENT_ID));
        REQUIRE_FALSE(listItemRepository.hasRowsOfSize(listName, ListItemEntity::ROW_SIZE_WITHOUT_TYPE));
        REQUIRE(listItemRepository.hasRowsOfSize(listName, ListItemEntity::ROW_SIZE));

        jsonService.load(configService.getListFilePath(listName.getName()));
        jsonService.write({ { "eeee", "legacy", "normal", "queued", "0", "0", "1", "1" } });
        listItemRepository.resetCache("");
        REQUIRE(listItemRepository.hasRowsOfSize(listName, ListItemEntity::ROW_SIZE_WITHOUT_PARENT_ID));

        jsonService.load(configService.getListFilePath(listName.getName()));
        jsonService.write({ { "eeee", "", "no type", "normal", "queued", "0", "0", "1", "1" } });
        listItemRepository.resetCache("");
        REQUIRE(listItemRepository.hasRowsOfSize(listName, ListItemEntity::ROW_SIZE_WITHOUT_TYPE));
        REQUIRE_FALSE(listItemRepository.hasRowsOfSize(listName, ListItemEntity::ROW_SIZE_WITHOUT_PARENT_ID));

        installation.wipe();
        installation.make();
    }

    SECTION("the type is stored before the status, and read back")
    {
        ListItemEntity item = listItemRepository.find("aaaa", listName);
        REQUIRE(item.getTypeSlug() == TypeService::DEFAULT_SLUG);
        item.setTypeSlug("bug");
        listItemRepository.update("aaaa", listName, item);
        listItemRepository.resetCache("");
        REQUIRE(listItemRepository.find("aaaa", listName).getTypeSlug() == "bug");

        const std::vector<std::string> row = ListItemEntity::makeVector(item);
        REQUIRE(row.size() == ListItemEntity::ROW_SIZE);
        REQUIRE(row[4] == "bug");
        REQUIRE(row[5] == "queued");

        installation.wipe();
        installation.make();
    }

    SECTION("a row with an unknown type is kept, with its type")
    {
        jsonService.load(configService.getListFilePath(listName.getName()));
        jsonService.write({ { "eeee", "", "typo", "normal", "chores", "queued", "0", "0", "1", "1" } });
        listItemRepository.resetCache("");
        std::vector<ListItemEntity> items = listItemRepository.get(listName);
        REQUIRE(items.size() == 1);
        REQUIRE(*items[0].getId() == "eeee");
        REQUIRE(items[0].getTypeSlug() == "chores");

        installation.wipe();
        installation.make();
    }
}
