#include "../../List/CurrentList.h"
#include "../../FileDataStorageRepositories/ListRepository.h"
#include "../../FileDataStorageRepositories/ListRuleRepository.h"
#include "../../Serializers/ConfSerializer.h"
#include "../../Serializers/CsvSerializer.h"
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

TEST_CASE("CurrentList with list rules", "[CurrentList][ListRule]")
{
    namespace fs = std::filesystem;
    IOService ioService("cli");
    ConfSerializer confService(ioService);
    JsonSerializer jsonService(ioService);
    CsvSerializer csvService(ioService);
    std::unique_ptr<DataSerializerInterface> listStoragePtr = std::make_unique<JsonSerializer>(ioService);
    std::unique_ptr<DataSerializerInterface> configStoragePtr = std::make_unique<ConfSerializer>(ioService);
    MockAppInitialization init(ioService, "_todoos_CurrentListRulesTest");
    MockAppInstallation installation(ioService, jsonService, confService, init);
    installation.wipe();
    installation.make();

    EventBus bus;
    ConfigRepository configRepository(configStoragePtr.get(), init.getConfigFilePath());
    ConfigRepository cacheRepository(configStoragePtr.get(), init.getCacheFilePath());
    ConfigService configService(ioService, init, configRepository, cacheRepository);
    ListRepository listRepository(configService, listStoragePtr.get());
    ListService listService(ioService, configService, listRepository, bus);
    ListRuleRepository listRuleRepository(&csvService, init.getListRulesFilePath());
    ListRuleService listRuleService(ioService, listRuleRepository, listService, configService);

    fs::path work = init.getAppDirPath() / "work";
    fs::create_directories(work);
    fs::create_directories(init.getAppDirPath() / "elsewhere");
    ListRuleContext inWork(work, init.getHomeDir());
    ListRuleContext elsewhere(init.getAppDirPath() / "elsewhere", init.getHomeDir());
    // the list in use is tempListName (MockAppInstallation)
    ListRuleEntity rule = listRuleService.add("dir", ".", "tempList2Name", inWork);
    Command show("show", {}, {}, "show");

    SECTION("a matching rule chooses the list over the list in use")
    {
        CurrentList currentList(configService, listRuleService, inWork);
        REQUIRE(currentList.determine(show).getName() == "tempList2Name");
        REQUIRE(currentList.determine(show).getVariant() == "default");
        REQUIRE(currentList.getAppliedRule(show)->getId() == rule.getId());
        REQUIRE(currentList.determine(show).getSource() == rule.describeAsSource());
    }

    SECTION("without a matching rule, the list in use")
    {
        CurrentList currentList(configService, listRuleService, elsewhere);
        REQUIRE(currentList.determine(show).getName() == "tempListName");
        REQUIRE_FALSE(currentList.getAppliedRule(show).has_value());
        REQUIRE(currentList.determine(show).getSource().empty());
    }

    SECTION("--list wins over the rule, and ignores its variant")
    {
        ListRuleEntity archived = rule;
        archived.setVariant("archive");
        listRuleRepository.update(rule.getId(), archived);

        Command command("show", {}, { { "list", "tempListName" } }, "show --list tempListName");
        CurrentList currentList(configService, listRuleService, inWork);
        REQUIRE(currentList.determine(command).getName() == "tempListName");
        REQUIRE(currentList.determine(command).getVariant() == "default");
        REQUIRE_FALSE(currentList.getAppliedRule(command).has_value());
        REQUIRE(currentList.determine(command).getSource().empty());
    }

    SECTION("the variant of the rule applies, --archived / --deleted win over it")
    {
        ListRuleEntity archived = rule;
        archived.setVariant("archive");
        listRuleRepository.update(rule.getId(), archived);
        CurrentList currentList(configService, listRuleService, inWork);

        REQUIRE(currentList.determine(show).getVariant() == "archive");
        Command deleted("show", {}, { { "deleted", "" } }, "show --deleted");
        REQUIRE(currentList.determine(deleted).getName() == "tempList2Name");
        REQUIRE(currentList.determine(deleted).getVariant() == "delete");
    }

    SECTION("a paused rule does not apply")
    {
        listRuleService.pause(rule.getId());
        CurrentList currentList(configService, listRuleService, inWork);
        REQUIRE(currentList.determine(show).getName() == "tempListName");
    }

    SECTION("determineName and determineVariant take the applied rule")
    {
        CurrentList currentList(configService, listRuleService, inWork);
        REQUIRE(currentList.determineName(show, rule) == "tempList2Name");
        REQUIRE(currentList.determineName(show, std::nullopt) == "tempListName");
        REQUIRE(CurrentList::determineVariant(show, std::nullopt) == "default");
    }

    installation.wipe();
}
