#include "../../Init/AppInstallation.h"
#include "../../IOService/IOService.h"
#include "../../List/ListItems/ListItemEntity.h"
#include "../../Serializers/ConfSerializer.h"
#include "../../Serializers/CsvSerializer.h"
#include "../../Serializers/JsonSerializer.h"
#include "../Mock/MockAppInitialization.h"
#include "../Mock/MockAppInstallation.h"
#include <catch2/catch_test_macros.hpp>

TEST_CASE("isNew returns true when main directory is not present", "[Installation]")
{
    // Create mock objects
    std::string channel = "cli";
    IOService ioService = IOService(channel);
    ConfSerializer confService = ConfSerializer(ioService);
    JsonSerializer jsonService = JsonSerializer(ioService);
    MockAppInitialization init(ioService, "_todoos_InstallationTest");
    MockAppInstallation installation(ioService, jsonService, confService, init);

    // Reset the main directory
    installation.wipe();

    // Check if main directory is not present before installation
    REQUIRE_FALSE(std::filesystem::exists(init.getMainDirPath()));

    // Run the installation
    REQUIRE(installation.isNew());
}

TEST_CASE("Installation creates directories and files correctly", "[Installation]")
{
    // Create mock objects
    std::string channel = "cli";
    IOService ioService = IOService(channel);
    ConfSerializer confService = ConfSerializer(ioService);
    JsonSerializer jsonService = JsonSerializer(ioService);
    MockAppInitialization init(ioService, "_todoos_InstallationTest");
    MockAppInstallation installation(ioService, jsonService, confService, init);

    // Reset the main directory
    installation.wipe();

    // Check if directories and files are not present before installation
    REQUIRE_FALSE(std::filesystem::exists(init.getMainDirPath()));
    REQUIRE_FALSE(std::filesystem::exists(init.getConfigDirPath()));
    REQUIRE_FALSE(std::filesystem::exists(init.getAppDirPath()));
    REQUIRE_FALSE(std::filesystem::exists(init.getConfigFilePath()));
    REQUIRE_FALSE(std::filesystem::exists(init.getDefaultListFilePath()));

    // Run the installation
    installation.make();

    // Check if directories and files are present after installation
    REQUIRE(std::filesystem::exists(init.getMainDirPath()));
    REQUIRE(std::filesystem::exists(init.getConfigDirPath()));
    REQUIRE(std::filesystem::exists(init.getAppDirPath()));
    REQUIRE(std::filesystem::exists(init.getConfigFilePath()));
    REQUIRE(std::filesystem::exists(init.getDefaultListFilePath()));
}

TEST_CASE("Populate default list file", "[Installation]")
{
    // Create mock objects
    std::string channel = "cli";
    IOService ioService = IOService(channel);
    ConfSerializer confService = ConfSerializer(ioService);
    JsonSerializer jsonService = JsonSerializer(ioService);
    MockAppInitialization init(ioService, "_todoos_InstallationTest");
    MockAppInstallation installation(ioService, jsonService, confService, init);

    // Reset the main directory
    installation.wipe();

    // Check if default list file is not present before installation
    REQUIRE_FALSE(std::filesystem::exists(init.getDefaultListFilePath()));

    // Run the installation
    installation.make();

    // Check if default list file is present after installation
    REQUIRE(std::filesystem::exists(init.getDefaultListFilePath()));

    // Check if default list file is populated correctly
    jsonService.load(init.getDefaultListFilePath());
    std::vector<std::vector<std::string>> defaultListData = jsonService.read(std::nullopt);
    REQUIRE(defaultListData.size() == 2);
    const std::vector<std::string> first = { "aaaa",   "",  "test 1", "normal",     "default",
                                             "queued", "0", "0",      "1712487259", "1712487259" };
    const std::vector<std::string> second = { "bbbb",    "",           "test 2", "minor",      "default",
                                              "started", "1712487259", "0",      "1712487272", "1712487272" };
    REQUIRE(defaultListData[0] == first);
    REQUIRE(defaultListData[1] == second);
}

TEST_CASE("Real installation writes welcome items with the current row layout", "[Installation]")
{
    IOService ioService = IOService("cli");
    ConfSerializer confService = ConfSerializer(ioService);
    JsonSerializer jsonService = JsonSerializer(ioService);
    CsvSerializer csvService = CsvSerializer(ioService);
    MockAppInitialization init(ioService, "_todoos_RealInstallationTest");
    AppInstallation installation(ioService, jsonService, csvService, confService, init);

    installation.wipe();
    installation.make();

    CsvSerializer reader = CsvSerializer(ioService);
    reader.load(init.getDefaultListFilePath());
    std::vector<std::vector<std::string>> rows = reader.read(0);
    REQUIRE(rows.size() == 4);
    for (const std::vector<std::string>& row : rows) {
        REQUIRE(row.size() == ListItemEntity::ROW_SIZE);
        REQUIRE(row[1].empty());
    }

    installation.wipe();
}
