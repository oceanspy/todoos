#include "../../Config/ConfigService.h"
#include "../../Serializers/ConfSerializer.h"
#include "../../Serializers/JsonSerializer.h"
#include "../Mock/MockAppInitialization.h"
#include "../Mock/MockAppInstallation.h"
#include <catch2/catch_test_macros.hpp>

TEST_CASE("ConfigServiceTest", "[ConfigService]")
{
    IOService ioService("cli");
    ConfSerializer confService = ConfSerializer(ioService);
    JsonSerializer jsonService = JsonSerializer(ioService);
    std::unique_ptr<DataSerializerInterface> fileDataConfigStorageServicePtr =
        std::make_unique<ConfSerializer>(ioService);
    MockAppInitialization init(ioService, "_todoos_ConfigServiceTest");
    MockAppInstallation installation(ioService, jsonService, confService, init);

    installation.wipe();
    installation.make();

    ConfigRepository configRepository(fileDataConfigStorageServicePtr.get(), init.getConfigFilePath());
    ConfigRepository cacheRepository(fileDataConfigStorageServicePtr.get(), init.getCacheFilePath());
    ConfigService configService(ioService, init, configRepository, cacheRepository);

    SECTION("get returns all config entries")
    {
        std::vector<ConfigEntity> configs = configService.get();
        REQUIRE(configs.size() > 0);
    }

    SECTION("getValue returns value for existing key")
    {
        std::string value = configService.getValue("defaultList");
        REQUIRE(value.empty() == false);
    }

    SECTION("getValue returns empty for non-existent key")
    {
        std::string value = configService.getValue("nonExistentKey");
        REQUIRE(value == "");
    }

    SECTION("isTrue returns true for 'true' values")
    {
        configService.edit("archiveWhenCompleted", "true");
        REQUIRE(configService.isTrue("archiveWhenCompleted") == true);

        configService.edit("archiveWhenCompleted", "false");
        REQUIRE(configService.isTrue("archiveWhenCompleted") == false);
    }

    SECTION("find returns entity for existing key")
    {
        ConfigEntity entity = configService.find("defaultList");
        REQUIRE(*entity.getKey() == "defaultList");
        REQUIRE(entity.getValue() != nullptr);
    }

    SECTION("find throws for non-existent key")
    {
        REQUIRE_THROWS_AS(configService.find("nonExistentKey"), std::invalid_argument);
    }

    SECTION("edit modifies existing config")
    {
        configService.edit("theme", "light");
        ConfigEntity entity = configService.find("theme");
        REQUIRE(*entity.getValue() == "light");

        // Restore
        configService.edit("theme", "default");
    }

    SECTION("getFileDataStorageType")
    {
        std::string type = configService.getFileDataStorageType();
        REQUIRE(type.empty() == false);
    }

    SECTION("getDefaultList")
    {
        std::string list = configService.getDefaultList();
        REQUIRE(list.empty() == false);
    }

    SECTION("getAppDirPath")
    {
        std::filesystem::path path = configService.getAppDirPath();
        REQUIRE(path.empty() == false);
    }

    SECTION("getAppDirPath expands a leading tilde")
    {
        std::filesystem::path home = init.getHomeDir();
        std::string original = configService.getValue("appDirStorage");

        configService.edit("appDirStorage", "~/.todoos");
        REQUIRE(configService.getAppDirPath() == home / ".todoos");

        // Restore
        configService.edit("appDirStorage", original);
    }

    SECTION("expandTilde replaces a leading tilde with the cached home directory")
    {
        std::filesystem::path home = init.getHomeDir();

        REQUIRE(configService.expandTilde("~") == home);
        REQUIRE(configService.expandTilde("~/") == home / "");
        REQUIRE(configService.expandTilde("~/.todoos/lists") == home / ".todoos/lists");
    }

    SECTION("expandTilde leaves other paths untouched")
    {
        REQUIRE(configService.expandTilde("") == std::filesystem::path(""));
        REQUIRE(configService.expandTilde("/etc/todoos") == std::filesystem::path("/etc/todoos"));
        REQUIRE(configService.expandTilde("relative/path") == std::filesystem::path("relative/path"));
        REQUIRE(configService.expandTilde("/tmp/~/todoos") == std::filesystem::path("/tmp/~/todoos"));
        REQUIRE(configService.expandTilde("~other/todoos") == std::filesystem::path("~other/todoos"));
    }

    SECTION("getCurrentListNameStr returns the list saved as in use")
    {
        std::string listName = configService.getCurrentListNameStr();
        REQUIRE(listName.empty() == false);
    }

    SECTION("add with unknown key throws")
    {
        REQUIRE_THROWS_AS(configService.add("unknownKey", "testValue"), std::invalid_argument);
    }

    SECTION("editCurrentList updates cache")
    {
        std::string originalList = configService.getCurrentListNameStr();
        configService.editCurrentList("newListValue");
        REQUIRE(configService.getCurrentListNameStr() == "newListValue");
        // Restore
        configService.editCurrentList(originalList);
    }

    SECTION("getDefaultSystemExtension returns non-empty")
    {
        std::string ext = configService.getDefaultSystemExtension();
        REQUIRE(ext.empty() == false);
    }

    SECTION("getListofListFilePath returns non-empty")
    {
        std::filesystem::path path = configService.getListofListFilePath();
        REQUIRE(path.empty() == false);
    }

    SECTION("getCurrentListFilePath returns non-empty")
    {
        std::filesystem::path path = configService.getCurrentListFilePath();
        REQUIRE(path.empty() == false);
    }

    SECTION("getListFilePath")
    {
        std::filesystem::path path = configService.getListFilePath("testList");
        REQUIRE(path.string().find("testList") != std::string::npos);
    }

    SECTION("getListArchiveFilePath")
    {
        std::filesystem::path path = configService.getListArchiveFilePath("testList");
        REQUIRE(path.string().find(".archive_testList") != std::string::npos);
    }

    SECTION("getListDeleteFilePath")
    {
        std::filesystem::path path = configService.getListDeleteFilePath("testList");
        REQUIRE(path.string().find(".del_testList") != std::string::npos);
    }

    SECTION("getListArchiveFilePathFromFilePath")
    {
        std::filesystem::path input = "/some/path/mylist.json";
        std::filesystem::path result = configService.getListArchiveFilePathFromFilePath(input);
        REQUIRE(result.string().find(".archive_mylist.json") != std::string::npos);

        // Already an archive path should return as-is
        std::filesystem::path archiveInput = "/some/path/.archive_mylist.json";
        std::filesystem::path archiveResult = configService.getListArchiveFilePathFromFilePath(archiveInput);
        REQUIRE(archiveResult == archiveInput);
    }

    SECTION("getListDeleteFilePathFromFilePath")
    {
        std::filesystem::path input = "/some/path/mylist.json";
        std::filesystem::path result = configService.getListDeleteFilePathFromFilePath(input);
        REQUIRE(result.string().find(".del_mylist.json") != std::string::npos);

        // Already a delete path should return as-is
        std::filesystem::path delInput = "/some/path/.del_mylist.json";
        std::filesystem::path delResult = configService.getListDeleteFilePathFromFilePath(delInput);
        REQUIRE(delResult == delInput);
    }
}
