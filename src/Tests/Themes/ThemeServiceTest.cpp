#include "../../Themes/ThemeService.h"
#include "../../Command/Command.h"
#include "../../Config/ConfigService.h"
#include "../../Events/EventBus.h"
#include "../../FileDataStorageRepositories/ConfigRepository.h"
#include "../../FileDataStorageRepositories/DescriptionRepository.h"
#include "../../FileDataStorageRepositories/ListItemRepository.h"
#include "../../FileDataStorageRepositories/ListRepository.h"
#include "../../Helpers/StringHelpers.h"
#include "../../List/CurrentList.h"
#include "../../List/ListItemService.h"
#include "../../List/ListItems/ListItemEntity.h"
#include "../../List/ListItems/PriorityService.h"
#include "../../List/ListItems/StatusService.h"
#include "../../List/ListService.h"
#include "../../Serializers/ConfSerializer.h"
#include "../../Serializers/JsonSerializer.h"
#include "../Mock/MockAppInitialization.h"
#include "../Mock/MockAppInstallation.h"
#include <catch2/catch_test_macros.hpp>

static ListItemEntity
buildItem(const std::string& value, ListName& listName)
{
    PriorityService priorityService;
    StatusService statusService;
    PriorityEntity priorityEntity = priorityService.getPriorityFromName("normal");
    StatusEntity statusEntity = statusService.getStatusFromName("queued");
    return ListItemEntity::set("aaaa", value, priorityEntity, statusEntity, 0, 0, 0, 0, listName);
}

TEST_CASE("ThemeService", "[ThemeService]")
{
    IOService ioService("cli");
    ConfSerializer confService(ioService);
    JsonSerializer jsonService(ioService);
    std::unique_ptr<DataSerializerInterface> fileDataStorageServicePtr = std::make_unique<JsonSerializer>(ioService);
    std::unique_ptr<DataSerializerInterface> fileDataConfigStorageServicePtr =
        std::make_unique<ConfSerializer>(ioService);

    MockAppInitialization init(ioService, "_todoos_ThemeServiceTest");
    MockAppInstallation installation(ioService, jsonService, confService, init);
    installation.wipe();
    installation.make();

    Command command("", {}, {}, "");
    ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
    ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
    ConfigService configService(ioService, init, configRepository, cacheRepository);

    PriorityService priorityService;
    StatusService statusService;
    ListItemRepository listItemRepository(
        configService, fileDataStorageServicePtr.get(), priorityService, statusService);
    DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());

    ListItemService listItemService(
        ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
    std::unique_ptr<DataSerializerInterface> jsonFileDataStorageServicePtr =
        std::make_unique<JsonSerializer>(ioService);
    ListRepository listRepository(configService, jsonFileDataStorageServicePtr.get());
    EventBus bus;
    ListService listService(ioService, configService, listRepository, bus);

    ListName listName = CurrentList(configService).determine(command);

    // ---- getTheme ---------------------------------------------------------------

    SECTION("getTheme — returns a non-null theme")
    {
        ThemeService service(ioService, configService, listService, listItemService);
        REQUIRE(service.getTheme() != nullptr);
    }

    SECTION("getTheme — returned theme is functional")
    {
        ThemeService service(ioService, configService, listService, listItemService);
        auto theme = service.getTheme();
        REQUIRE_NOTHROW(theme->printListTitleRow());
    }

    // ---- substractConsoleRowLength ----------------------------------------------

    SECTION("substractConsoleRowLength — larger subtraction gives shorter title row")
    {
        // Regardless of terminal width, subtracting more always produces a narrower row
        ThemeService serviceA(ioService, configService, listService, listItemService);
        ThemeService serviceB(ioService, configService, listService, listItemService);
        auto themeSmallSub = serviceA.substractConsoleRowLength(5).getTheme();
        auto themeLargeSub = serviceB.substractConsoleRowLength(20).getTheme();
        std::size_t smallSubLen = StringHelpers::countCharsWithoutBashCodes(themeSmallSub->printListTitleRow());
        std::size_t largeSubLen = StringHelpers::countCharsWithoutBashCodes(themeLargeSub->printListTitleRow());
        REQUIRE(smallSubLen > largeSubLen);
    }

    SECTION("substractConsoleRowLength — zero substract is a no-op")
    {
        ThemeService service(ioService, configService, listService, listItemService);
        auto themeNoSub = service.getTheme();
        auto themeSub0 = service.substractConsoleRowLength(0).getTheme();
        REQUIRE(themeNoSub->printListTitleRow() == themeSub0->printListTitleRow());
    }

    // ---- adaptConsoleRowLengthWithMaxItemValueLength ----------------------------

    SECTION("adaptConsoleRowLengthWithMaxItemValueLength — short items does not throw")
    {
        ThemeService service(ioService, configService, listService, listItemService);
        std::vector<ListItemEntity> items = { buildItem("short title", listName) };
        REQUIRE_NOTHROW(service.adaptConsoleRowLengthWithMaxItemValueLength(items).getTheme());
    }

    SECTION("adaptConsoleRowLengthWithMaxItemValueLength — empty items does not throw")
    {
        ThemeService service(ioService, configService, listService, listItemService);
        REQUIRE_NOTHROW(service.adaptConsoleRowLengthWithMaxItemValueLength({}).getTheme());
    }

    SECTION("adaptConsoleRowLengthWithMaxItemValueLength — long items does not throw")
    {
        ThemeService service(ioService, configService, listService, listItemService);
        std::string longTitle(90, 'x');
        std::vector<ListItemEntity> items = { buildItem(longTitle, listName) };
        REQUIRE_NOTHROW(service.adaptConsoleRowLengthWithMaxItemValueLength(items).getTheme());
    }
}
