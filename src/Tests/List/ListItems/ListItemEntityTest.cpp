#define CATCH_CONFIG_MAIN
#include "../../../List/ListItems/ListItemEntity.h"
#include "../../../FileDataStorageRepositories/ListRepository.h"
#include "../../../IOService/IOService.h"
#include "../../../List/CurrentList.h"
#include "../../../List/ListService.h"
#include "../../../Serializers/ConfSerializer.h"
#include "../../../Serializers/JsonSerializer.h"
#include "../../Mock/MockAppInitialization.h"
#include "../../Mock/MockAppInstallation.h"
#include <catch2/catch_test_macros.hpp>

TEST_CASE("ListItemEntity tests", "[ListItemEntity]")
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
    installation.wipe();
    installation.make();

    Command command = Command("", {}, {}, "");
    ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
    ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
    ConfigService configService(ioService, init, configRepository, cacheRepository);
    PriorityService priorityService = PriorityService();
    StatusService statusService = StatusService();
    ListRepository listRepository(configService, fileDataStorageServicePtr.get());
    EventBus bus = EventBus();
    ListService listService(ioService, configService, listRepository, bus);
    ListName listName = CurrentList(configService).determine(command);

    SECTION("Test setting and getting properties")
    {
        // Create a ListItemEntity object
        ListItemEntity listItemEntity(listName);

        // Set properties
        std::string id = "aaaa";
        int position = 1;
        std::string value = "test_value";
        std::string priority = "normal";
        std::string status = "started";
        time_t dueAt = 0;
        time_t closedAt = 0;
        time_t createdAt = time(nullptr);
        time_t updatedAt = time(nullptr);

        listItemEntity.setId(id);
        listItemEntity.setPosition(position);
        listItemEntity.setValue(value);
        PriorityEntity priorityEntity = priorityService.getPriorityFromName(priority);
        listItemEntity.setPriority(priorityEntity);
        StatusEntity statusEntity = statusService.getStatusFromName(status);
        listItemEntity.setStatus(statusEntity);
        listItemEntity.setDueAt(dueAt);
        listItemEntity.setClosedAt(closedAt);
        listItemEntity.setCreatedAt(createdAt);
        listItemEntity.setUpdatedAt(updatedAt);

        // Verify that the values are set correctly
        REQUIRE(*listItemEntity.getId() == id);
        REQUIRE(*listItemEntity.getPosition() == position);
        REQUIRE((*listItemEntity.getListName()).getName() == "tempListName");
        REQUIRE(*listItemEntity.getValue() == value);
        REQUIRE(*(*listItemEntity.priority()).getName() == priority);
        REQUIRE(*(*listItemEntity.status()).getName() == status);
        REQUIRE(*listItemEntity.getCreatedAt() == createdAt);
        REQUIRE(*listItemEntity.getUpdatedAt() == updatedAt);
    }

    SECTION("Test setting properties with set method")
    {
        // Set properties using set method
        std::string id = "aaaa";
        std::string value = "test_value";
        std::string priority = "normal";
        int priorityId = priorityService.getIdFromName(priority);
        std::string status = "started";
        int statusId = statusService.getIdFromName(status);
        time_t createdAt = time(nullptr);
        time_t updatedAt = time(nullptr);

        PriorityEntity priorityEntity = priorityService.getPriorityFromName(priority);
        StatusEntity statusEntity = statusService.getStatusFromName(status);
        ListItemEntity listItemEntity =
            ListItemEntity::set(id, value, priorityEntity, statusEntity, 0, 0, createdAt, updatedAt, listName);

        // Verify that the values are set correctly
        REQUIRE(*listItemEntity.getId() == id);
        REQUIRE((*listItemEntity.getListName()).getName() == "tempListName");
        REQUIRE(*listItemEntity.getValue() == value);
        REQUIRE(*(*listItemEntity.priority()).getName() == priority);
        REQUIRE(*(*listItemEntity.status()).getName() == status);
        REQUIRE(*listItemEntity.getCreatedAt() == createdAt);
        REQUIRE(*listItemEntity.getUpdatedAt() == updatedAt);
    }

    SECTION("Test setting properties with invalid data")
    {
        // Create a ListItemEntity object
        ListItemEntity listItemEntity(listName);

        // Set invalid properties
        std::string invalidId;
        std::string validId = "aaaa";
        int invalidPosition = -1;
        int validPosition = 1;
        std::string invalidValue;
        std::string validValue = "test value";
        time_t invalidCreatedAt = -1;
        time_t invalidUpdatedAt = -1;
        time_t validCreatedAt = time(nullptr);
        time_t validUpdatedAt = time(nullptr);

        // Attempt to set invalid properties
        REQUIRE_THROWS(listItemEntity.setId(invalidId));
        invalidId = "invalid_id";
        REQUIRE_THROWS(listItemEntity.setId(invalidId));
        listItemEntity.setId(validId);
        REQUIRE_THROWS(listItemEntity.setPosition(invalidPosition));
        listItemEntity.setPosition(validPosition);
        REQUIRE_THROWS(listItemEntity.setValue(invalidValue));
        listItemEntity.setValue(validValue);
        REQUIRE_THROWS(listItemEntity.setCreatedAt(invalidCreatedAt));
        listItemEntity.setCreatedAt(validCreatedAt);
        REQUIRE_THROWS(listItemEntity.setUpdatedAt(invalidUpdatedAt));
        listItemEntity.setUpdatedAt(validUpdatedAt);

        // Verify that the values remain unchanged (default values)
        REQUIRE(*listItemEntity.getId() == validId);
        REQUIRE(*listItemEntity.getPosition() == validPosition);
        REQUIRE((*listItemEntity.getListName()).getName() == "tempListName");
        REQUIRE(*listItemEntity.getValue() == validValue);
        REQUIRE(*listItemEntity.getCreatedAt() == validCreatedAt);
        REQUIRE(*listItemEntity.getUpdatedAt() == validUpdatedAt);
    }

    SECTION("parent_id: empty by default, validated, and stored right after the id")
    {
        ListItemEntity entity(listName);
        REQUIRE(*entity.getParentId() == "");
        REQUIRE_FALSE(entity.hasParent());

        REQUIRE_THROWS(entity.setParentId("ab"));
        REQUIRE_THROWS(entity.setParentId("ab-d"));
        entity.setParentId("abcd");
        REQUIRE(entity.hasParent());
        entity.setParentId("abcda");
        REQUIRE(*entity.getParentId() == "abcda");
        entity.setParentId("");
        REQUIRE_FALSE(entity.hasParent());

        std::vector<std::string> row = { "efgh", "abcd", "child", "normal", "default", "queued", "0", "0", "10", "20" };
        ListItemEntity fromRow = ListItemEntity::setFromVector(priorityService, statusService, row, listName);
        REQUIRE(*fromRow.getId() == "efgh");
        REQUIRE(*fromRow.getParentId() == "abcd");
        REQUIRE(*fromRow.getValue() == "child");
        REQUIRE(*fromRow.getUpdatedAt() == 20);
        REQUIRE(ListItemEntity::makeVector(fromRow) == row);
    }

    SECTION("type: default by default, stored before the status")
    {
        ListItemEntity listItemEntity(listName);
        REQUIRE(listItemEntity.getTypeSlug() == TypeService::DEFAULT_SLUG);

        std::vector<std::string> row = { "efgh", "", "typed", "normal", "bug", "queued", "0", "0", "10", "20" };
        ListItemEntity fromRow = ListItemEntity::setFromVector(priorityService, statusService, row, listName);
        REQUIRE(fromRow.getTypeSlug() == "bug");
        REQUIRE(*(*fromRow.status()).getCommandName() == "queued");
        REQUIRE(ListItemEntity::makeVector(fromRow) == row);
    }

    SECTION("setFromVector keeps any type, known or not; an empty one is default")
    {
        std::vector<std::string> row = { "efgh", "", "typed", "normal", "Bug", "queued", "0", "0", "10", "20" };
        REQUIRE(ListItemEntity::setFromVector(priorityService, statusService, row, listName).getTypeSlug() == "Bug");
        row[4] = "";
        REQUIRE(ListItemEntity::setFromVector(priorityService, statusService, row, listName).getTypeSlug() ==
                TypeService::DEFAULT_SLUG);
    }

    SECTION("setFromVector refuses rows that do not have the 10-column layout")
    {
        std::vector<std::string> withoutParentId = { "efgh", "child", "normal", "queued", "0", "0", "10", "20" };
        REQUIRE_THROWS_AS(ListItemEntity::setFromVector(priorityService, statusService, withoutParentId, listName),
                          std::invalid_argument);
        std::vector<std::string> withoutType = { "efgh", "", "child", "normal", "queued", "0", "0", "10", "20" };
        REQUIRE_THROWS_AS(ListItemEntity::setFromVector(priorityService, statusService, withoutType, listName),
                          std::invalid_argument);
    }
}
