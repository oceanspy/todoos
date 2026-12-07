#include "../../UseCase/ListRulesUseCase.h"
#include "../../Command/CommandOption.h"
#include "../../Command/CommandRegistry.h"
#include "../../Command/CommandService.h"
#include "../../Events/EventBus.h"
#include "../../FileDataStorageRepositories/ListItemRepository.h"
#include "../../FileDataStorageRepositories/ListRepository.h"
#include "../../FileDataStorageRepositories/ListRuleRepository.h"
#include "../../FileStorage/FileStorageService.h"
#include "../../Help/HelpPrinter.h"
#include "../../Serializers/ConfSerializer.h"
#include "../../Serializers/CsvSerializer.h"
#include "../../Serializers/JsonSerializer.h"
#include "../../Themes/ThemeService.h"
#include "../../UseCase/AddListRuleUseCase.h"
#include "../../UseCase/ShowUseCase.h"
#include "../../UseCase/SwitchListUseCase.h"
#include "../Mock/MockAppInitialization.h"
#include "../Mock/MockAppInstallation.h"
#include <catch2/catch_test_macros.hpp>

TEST_CASE("List rules use cases", "[UseCase][ListRule]")
{
    namespace fs = std::filesystem;
    IOService ioService("cli");
    ConfSerializer confService(ioService);
    JsonSerializer jsonService(ioService);
    CsvSerializer csvService(ioService);
    std::unique_ptr<DataSerializerInterface> storagePtr = std::make_unique<JsonSerializer>(ioService);
    std::unique_ptr<DataSerializerInterface> configStoragePtr = std::make_unique<ConfSerializer>(ioService);
    MockAppInitialization init(ioService, "_todoos_UseCaseListRules");
    MockAppInstallation installation(ioService, jsonService, confService, init);
    installation.wipe();
    installation.make();

    EventBus bus;
    CommandRegistry commandList;
    CommandOption commandOption;
    CommandService commandService(commandList, commandOption);
    HelpPrinter help(ioService);
    ConfigRepository configRepository(configStoragePtr.get(), init.getConfigFilePath());
    ConfigRepository cacheRepository(configStoragePtr.get(), init.getCacheFilePath());
    ConfigService configService(ioService, init, configRepository, cacheRepository);
    PriorityService priorityService;
    StatusService statusService;
    ListItemRepository listItemRepository(configService, storagePtr.get(), priorityService, statusService);
    DescriptionRepository descriptionRepository(configService.getDescriptionsDirPath());
    ListItemService listItemService(
        ioService, configService, listItemRepository, descriptionRepository, priorityService, statusService);
    ListRepository listRepository(configService, storagePtr.get());
    ListService listService(ioService, configService, listRepository, bus);
    ThemeService themeService(ioService, configService, listService, listItemService);
    FileStorageService fileStorageService(ioService, configService);
    ListRuleRepository listRuleRepository(&csvService, init.getListRulesFilePath());
    ListRuleService listRuleService(ioService, listRuleRepository, listService, configService);

    fs::path work = init.getAppDirPath() / "work";
    fs::create_directories(work);
    ListRuleContext inWork(work, init.getHomeDir());

    SECTION("use {list} --when dir:. adds a rule and keeps the list in use")
    {
        Command command("use", { "tempList2Name" }, { { "when", "dir:." } }, "use tempList2Name --when dir:.");
        REQUIRE_NOTHROW(AddListRuleUseCase(ioService, listRuleService, inWork).execute(command));
        REQUIRE(listRuleService.get().size() == 1);
        REQUIRE(listRuleService.get()[0].getList() == "tempList2Name");
        REQUIRE(configService.getCurrentListNameStr() == "tempListName");
    }

    SECTION("use --when adds nothing without a list, a type, or with an unknown list")
    {
        Command noList("use", {}, { { "when", "dir:." } }, "use --when dir:.");
        Command noType("use", { "tempList2Name" }, { { "when", "." } }, "use tempList2Name --when .");
        Command unknownList("use", { "nope" }, { { "when", "dir:." } }, "use nope --when dir:.");
        REQUIRE_NOTHROW(AddListRuleUseCase(ioService, listRuleService, inWork).execute(noList));
        REQUIRE_NOTHROW(AddListRuleUseCase(ioService, listRuleService, inWork).execute(noType));
        REQUIRE_NOTHROW(AddListRuleUseCase(ioService, listRuleService, inWork).execute(unknownList));
        REQUIRE(listRuleService.get().empty());
    }

    SECTION("list rules shows the rules, with or without any")
    {
        Command rules("rules", {}, {}, "rules");
        REQUIRE_NOTHROW(ListRulesUseCase(ioService, listRuleService, inWork).execute(rules));
        listRuleService.add("dir", ".", "tempList2Name", inWork);
        listRuleRepository.create(ListRuleEntity("zzzz", "dir", "~", "nope"));
        REQUIRE_NOTHROW(ListRulesUseCase(ioService, listRuleService, inWork).execute(rules));
    }

    SECTION("list rules pause / resume / remove {id}")
    {
        std::string id = listRuleService.add("dir", ".", "tempList2Name", inWork).getId();
        ListRulesUseCase useCase(ioService, listRuleService, inWork);

        Command pause("rules", { "pause", id }, {}, "rules pause " + id);
        useCase.execute(pause);
        REQUIRE_FALSE(listRuleService.find(id).isActive());

        Command resume("rules", { "resume", id }, {}, "rules resume " + id);
        useCase.execute(resume);
        REQUIRE(listRuleService.find(id).isActive());

        Command remove("rules", { "remove", id }, {}, "rules remove " + id);
        useCase.execute(remove);
        REQUIRE(listRuleService.get().empty());
    }

    SECTION("list rules with an unknown action, a bad or unknown id changes nothing")
    {
        std::string id = listRuleService.add("dir", ".", "tempList2Name", inWork).getId();
        ListRulesUseCase useCase(ioService, listRuleService, inWork);
        Command unknownAction("rules", { "drop", id }, {}, "rules drop " + id);
        Command badId("rules", { "pause", "toolong" }, {}, "rules pause toolong");
        Command noId("rules", { "pause" }, {}, "rules pause");
        Command unknownId("rules", { "pause", "zz99" }, {}, "rules pause zz99");
        REQUIRE_NOTHROW(useCase.execute(unknownAction));
        REQUIRE_NOTHROW(useCase.execute(badId));
        REQUIRE_NOTHROW(useCase.execute(noId));
        REQUIRE_NOTHROW(useCase.execute(unknownId));
        REQUIRE(listRuleService.find(id).isActive());
        REQUIRE(listRuleService.get().size() == 1);
    }

    SECTION("use {list} with a rule choosing another list here still switches, and warns")
    {
        ListRuleEntity rule = listRuleService.add("dir", ".", "tempListName", inWork);
        Command command("use", { "tempList2Name" }, {}, "use tempList2Name");
        ListName currentList("tempListName", "default");
        SwitchListUseCase useCase(
            ioService, commandService, listService, listItemService, fileStorageService, configService, themeService);
        REQUIRE_NOTHROW(useCase.execute(command, currentList, rule));
        REQUIRE(configService.getCurrentListNameStr() == "tempList2Name");
    }

    SECTION("show tells which rule chose the list")
    {
        ListRuleEntity rule = listRuleService.add("dir", ".", "tempList2Name", inWork);
        Command command("show", {}, {}, "show");
        ListName currentList("tempList2Name", "default", rule.describeAsSource());
        REQUIRE_NOTHROW(
            ShowUseCase(ioService, help, commandService, configService, listService, listItemService, themeService)
                .execute(command, currentList));
    }

    installation.wipe();
}
