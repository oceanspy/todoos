#include "../../../List/Rules/ListRuleService.h"
#include "../../../FileDataStorageRepositories/ListRepository.h"
#include "../../../FileDataStorageRepositories/ListRuleRepository.h"
#include "../../../Serializers/ConfSerializer.h"
#include "../../../Serializers/CsvSerializer.h"
#include "../../../Serializers/JsonSerializer.h"
#include "../../Mock/MockAppInitialization.h"
#include "../../Mock/MockAppInstallation.h"
#include <catch2/catch_test_macros.hpp>
#include <set>

TEST_CASE("ListRuleService", "[ListRule]")
{
    namespace fs = std::filesystem;
    IOService ioService("cli");
    ConfSerializer confService(ioService);
    JsonSerializer jsonService(ioService);
    CsvSerializer csvService(ioService);
    std::unique_ptr<DataSerializerInterface> listStoragePtr = std::make_unique<JsonSerializer>(ioService);
    std::unique_ptr<DataSerializerInterface> configStoragePtr = std::make_unique<ConfSerializer>(ioService);
    MockAppInitialization init(ioService, "_todoos_ListRuleServiceTest");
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
    ListRuleService service(ioService, listRuleRepository, listService, configService);

    // home is the temp dir for the mock: rules are stored as ~/_todoos_ListRuleServiceTest/...
    fs::path base = init.getAppDirPath();
    fs::create_directories(base / "work" / "sub");
    fs::create_directories(base / "other");
    fs::path home = init.getHomeDir();
    std::string work = DirListRuleMatcher::contract(fs::weakly_canonical(base / "work"), home);
    std::string sub = DirListRuleMatcher::contract(fs::weakly_canonical(base / "work" / "sub"), home);
    ListRuleContext inWork(base / "work", home);
    ListRuleContext inSub(base / "work" / "sub", home);
    ListRuleContext inOther(base / "other", home);

    SECTION("add stores an active dir rule with a 4-char id, default variant and priority 100")
    {
        ListRuleEntity rule = service.add("dir", ".", "tempList2Name", inWork);
        REQUIRE(rule.getId().size() == 4);
        REQUIRE(rule.getType() == "dir");
        REQUIRE(rule.getRule() == work);
        REQUIRE(rule.getList() == "tempList2Name");
        REQUIRE(rule.getVariant() == "default");
        REQUIRE(rule.getPriority() == 100);
        REQUIRE(rule.isActive());
        REQUIRE(service.get().size() == 1);
        REQUIRE(service.find(rule.getId()).getRule() == work);
    }

    SECTION("add on the same directory points the rule to the new list, active again")
    {
        ListRuleEntity first = service.add("dir", ".", "tempListName", inWork);
        service.pause(first.getId());
        ListRuleEntity second = service.add("dir", (base / "work").string(), "tempList2Name", inOther);
        REQUIRE(second.getId() == first.getId());
        REQUIRE(service.get().size() == 1);
        REQUIRE(service.find(first.getId()).getList() == "tempList2Name");
        REQUIRE(service.find(first.getId()).isActive());
    }

    SECTION("add refuses an unknown list, an unknown type and a missing directory")
    {
        REQUIRE_THROWS_AS(service.add("dir", ".", "nope", inWork), std::invalid_argument);
        REQUIRE_THROWS_AS(service.add("net", "home", "tempListName", inWork), std::invalid_argument);
        REQUIRE_THROWS_AS(service.add("dir", "missing", "tempListName", inWork), std::invalid_argument);
        REQUIRE(service.get().empty());
    }

    SECTION("findByTypeAndRule")
    {
        service.add("dir", ".", "tempListName", inWork);
        REQUIRE(service.findByTypeAndRule("dir", work).has_value());
        REQUIRE_FALSE(service.findByTypeAndRule("dir", sub).has_value());
    }

    SECTION("find, remove, pause and resume an unknown id throw")
    {
        REQUIRE_THROWS_AS(service.find("zz99"), std::invalid_argument);
        REQUIRE_THROWS_AS(service.remove("zz99"), std::invalid_argument);
        REQUIRE_THROWS_AS(service.pause("zz99"), std::invalid_argument);
        REQUIRE_THROWS_AS(service.resume("zz99"), std::invalid_argument);
    }

    SECTION("pause, resume and remove")
    {
        ListRuleEntity rule = service.add("dir", ".", "tempList2Name", inWork);
        REQUIRE_FALSE(service.pause(rule.getId()).isActive());
        REQUIRE_FALSE(service.find(rule.getId()).isActive());
        REQUIRE(service.resume(rule.getId()).isActive());
        REQUIRE(service.find(rule.getId()).isActive());
        service.remove(rule.getId());
        REQUIRE(service.get().empty());
    }

    SECTION("findMatching: the rule of the directory, in subdirectories too, none elsewhere")
    {
        ListRuleEntity rule = service.add("dir", ".", "tempList2Name", inWork);
        REQUIRE(service.findMatching(inWork)->getId() == rule.getId());
        REQUIRE(service.findMatching(inSub)->getId() == rule.getId());
        REQUIRE_FALSE(service.findMatching(inOther).has_value());
    }

    SECTION("findMatching: the deepest directory wins at equal priority")
    {
        service.add("dir", ".", "tempListName", inWork);
        ListRuleEntity deep = service.add("dir", ".", "tempList2Name", inSub);
        REQUIRE(service.findMatching(inSub)->getId() == deep.getId());
        REQUIRE(service.findMatching(inWork)->getList() == "tempListName");
    }

    SECTION("findMatching: a higher priority beats a deeper directory")
    {
        listRuleRepository.save({ ListRuleEntity::setFromVector({ "aaaa", "dir", work, "tempListName", "", "200" }),
                                  ListRuleEntity::setFromVector({ "bbbb", "dir", sub, "tempList2Name", "", "100" }) });
        REQUIRE(service.findMatching(inSub)->getId() == "aaaa");
    }

    SECTION("findMatching: the first rule of the file wins a full tie")
    {
        listRuleRepository.save({ ListRuleEntity("aaaa", "dir", work, "tempListName"),
                                  ListRuleEntity("bbbb", "dir", work, "tempList2Name") });
        REQUIRE(service.findMatching(inWork)->getId() == "aaaa");
    }

    SECTION("findMatching skips paused rules, missing lists, invalid variants and unknown types")
    {
        ListRuleEntity paused("aaaa", "dir", sub, "tempListName");
        paused.setStatus("paused");
        ListRuleEntity missingList("bbbb", "dir", sub, "nope");
        ListRuleEntity badVariant = ListRuleEntity::setFromVector({ "cccc", "dir", sub, "tempListName", "weird" });
        ListRuleEntity unknownType("dddd", "net", "home", "tempListName");
        ListRuleEntity fallback("eeee", "dir", work, "tempList2Name");
        listRuleRepository.save({ paused, missingList, badVariant, unknownType, fallback });

        REQUIRE(service.findMatching(inSub)->getId() == "eeee");
    }

    SECTION("getProblem and isApplicable")
    {
        REQUIRE(service.getProblem(ListRuleEntity("aaaa", "dir", work, "tempListName")).empty());
        REQUIRE(service.getProblem(ListRuleEntity("aaaa", "dir", work, "nope")) == "list not found");
        REQUIRE(service.getProblem(ListRuleEntity("aaaa", "net", "x", "tempListName")) == "unknown type");
        ListRuleEntity badVariant("aaaa", "dir", work, "tempListName");
        badVariant.setVariant("weird");
        REQUIRE(service.getProblem(badVariant) == "invalid variant");
        REQUIRE_FALSE(service.isApplicable(badVariant));

        ListRuleEntity paused("aaaa", "dir", work, "tempListName");
        paused.setStatus("paused");
        REQUIRE(service.isApplicable(paused));
    }

    SECTION("matches is false for an unknown type")
    {
        REQUIRE(service.matches(ListRuleEntity("aaaa", "dir", work, "tempListName"), inWork));
        REQUIRE_FALSE(service.matches(ListRuleEntity("aaaa", "net", work, "tempListName"), inWork));
    }

    SECTION("types and matchers")
    {
        REQUIRE(service.isTypeSupported("dir"));
        REQUIRE_FALSE(service.isTypeSupported("net"));
        REQUIRE_NOTHROW(service.getMatcher("dir"));
        REQUIRE_THROWS_AS(service.getMatcher("net"), std::invalid_argument);
    }

    SECTION("generateId gives distinct 4-char ids")
    {
        std::set<std::string> ids;
        for (int i = 0; i < 20; i++) {
            ListRuleEntity rule("", "dir", work + std::to_string(i), "tempListName");
            rule.setId(service.generateId());
            listRuleRepository.create(rule);
            REQUIRE(rule.getId().size() == 4);
            ids.insert(rule.getId());
        }
        REQUIRE(ids.size() == 20);
    }

    SECTION("parseWhen splits type and value at the first colon")
    {
        REQUIRE(ListRuleService::parseWhen("dir:~/work") == std::pair<std::string, std::string>{ "dir", "~/work" });
        REQUIRE(ListRuleService::parseWhen("dir:") == std::pair<std::string, std::string>{ "dir", "" });
        REQUIRE(ListRuleService::parseWhen("dir:C:/x") == std::pair<std::string, std::string>{ "dir", "C:/x" });
        REQUIRE_THROWS_AS(ListRuleService::parseWhen("~/work"), std::invalid_argument);
        REQUIRE_THROWS_AS(ListRuleService::parseWhen(":~/work"), std::invalid_argument);
    }

    SECTION("renameList and removeList keep the rules in line with the lists")
    {
        listRuleRepository.save({ ListRuleEntity("aaaa", "dir", work, "tempListName"),
                                  ListRuleEntity("bbbb", "dir", sub, "tempList2Name"),
                                  ListRuleEntity("cccc", "dir", "~", "tempListName") });

        REQUIRE(service.renameList("tempListName", "renamed") == 2);
        REQUIRE(service.find("aaaa").getList() == "renamed");
        REQUIRE(service.find("bbbb").getList() == "tempList2Name");
        REQUIRE(service.renameList("nope", "x") == 0);

        REQUIRE(service.removeList("renamed") == 2);
        REQUIRE(service.get().size() == 1);
        REQUIRE(service.removeList("nope") == 0);
    }

    SECTION("renaming or removing a list through ListService updates the rules")
    {
        service.subscribeToEvents(bus);
        listRuleRepository.save({ ListRuleEntity("aaaa", "dir", work, "tempList2Name") });

        listService.edit("tempList2Name", "renamedList");
        REQUIRE(service.find("aaaa").getList() == "renamedList");

        std::string name = "renamedList";
        listService.remove(name);
        REQUIRE(service.get().empty());
    }

    installation.wipe();
}
