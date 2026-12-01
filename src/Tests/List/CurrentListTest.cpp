#include "../../List/CurrentList.h"
#include "../../Serializers/ConfSerializer.h"
#include "../../Serializers/JsonSerializer.h"
#include "../Mock/MockAppInitialization.h"
#include "../Mock/MockAppInstallation.h"
#include <catch2/catch_test_macros.hpp>

TEST_CASE("CurrentListTest", "[CurrentList]")
{
    IOService ioService("cli");
    ConfSerializer confService = ConfSerializer(ioService);
    JsonSerializer jsonService = JsonSerializer(ioService);
    std::unique_ptr<DataSerializerInterface> fileDataConfigStorageServicePtr =
        std::make_unique<ConfSerializer>(ioService);
    MockAppInitialization init(ioService, "_todoos_CurrentListTest");
    MockAppInstallation installation(ioService, jsonService, confService, init);

    installation.wipe();
    installation.make();

    ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
    ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
    ConfigService configService(ioService, init, configRepository, cacheRepository);
    CurrentList currentList(configService);

    SECTION("without options, the list saved as in use in its default variant")
    {
        Command command("show", {}, {}, "show");
        ListName listName = currentList.determine(command);

        REQUIRE(listName.getName() == configService.getCurrentListNameStr());
        REQUIRE(listName.getVariant() == "default");
    }

    SECTION("--list overrides the list saved as in use")
    {
        Command command("show", {}, { { "list", "myList" } }, "show --list myList");
        ListName listName = currentList.determine(command);

        REQUIRE(listName.getName() == "myList");
        REQUIRE(listName.getVariant() == "default");
    }

    SECTION("--archived selects the archive variant")
    {
        Command command("show", {}, { { "archived", "" } }, "show --archived");
        REQUIRE(currentList.determine(command).getVariant() == "archive");
    }

    SECTION("--deleted selects the delete variant")
    {
        Command command("show", {}, { { "deleted", "" } }, "show --deleted");
        REQUIRE(currentList.determine(command).getVariant() == "delete");
    }

    SECTION("--list and --archived combine")
    {
        Command command("show", {}, { { "list", "myList" }, { "archived", "" } }, "show --list myList --archived");
        ListName listName = currentList.determine(command);

        REQUIRE(listName.getName() == "myList");
        REQUIRE(listName.getVariant() == "archive");
    }

    installation.wipe();
}
