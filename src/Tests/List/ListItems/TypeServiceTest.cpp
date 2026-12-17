#include "../../../List/ListItems/TypeService.h"
#include "../../../FileDataStorageRepositories/TypeRepository.h"
#include "../../../Helpers/TerminalStyle.h"
#include "../../../IOService/IOService.h"
#include "../../../List/ListItems/StatusService.h"
#include <catch2/catch_test_macros.hpp>
#include <filesystem>
#include <fstream>
#include <stdexcept>

TEST_CASE("TypeService", "[TypeService]")
{
    IOService ioService("cli");
    const std::filesystem::path dir = std::filesystem::temp_directory_path() / "_todoos_TypeServiceTest";
    std::filesystem::remove_all(dir);
    std::filesystem::create_directories(dir);
    const std::filesystem::path file = dir / ".types.json";
    TypeService typeService{ TypeRepository(ioService, file) };

    SECTION("a new catalogue: default (built in) and the usual types, written on first use")
    {
        REQUIRE_FALSE(std::filesystem::exists(file));
        REQUIRE(typeService.getSlugs() ==
                std::vector<std::string>{ "default", "feature", "bug", "quick", "chore", "external" });
        REQUIRE(typeService.getSlugsAsString() == "default feature bug quick chore external ");
        REQUIRE(std::filesystem::exists(file));

        // default is not in the file: it is built in
        TypeRepository repository(ioService, file);
        REQUIRE(repository.get().size() == 5);
    }

    SECTION("no catalogue written when the data directory doesn't exist")
    {
        TypeService orphan{ TypeRepository(ioService, dir / "missing" / ".types.json") };
        REQUIRE(orphan.isSlugValid("bug"));
        REQUIRE_FALSE(std::filesystem::exists(dir / "missing"));
    }

    SECTION("find: name and color, none for default")
    {
        REQUIRE(typeService.find("default").getName() == "Default");
        REQUIRE(typeService.find("default").getColor().empty());
        REQUIRE(typeService.find("feature").getName() == "Feature");
        REQUIRE(typeService.find("feature").getColor() == LIGHT_BLUE);
        REQUIRE(typeService.find("bug").getColor() == RED);
        REQUIRE(typeService.find("quick").getColor() == LIGHT_YELLOW);
        REQUIRE(typeService.find("chore").getColor() == YELLOW);
        REQUIRE(typeService.find("external").getColor() == GRAY);
    }

    SECTION("find: an unknown slug shows in gray under its slug; it can't be given")
    {
        REQUIRE(typeService.find("task").getName() == "task");
        REQUIRE(typeService.find("task").getColor() == GRAY);
        REQUIRE_FALSE(typeService.isSlugValid("task"));
        REQUIRE_FALSE(typeService.isSlugValid("Bug"));
        REQUIRE_FALSE(typeService.isSlugValid(""));
    }

    SECTION("add: the name defaults to the capitalized slug, the color is typed freely; kept in the file")
    {
        REQUIRE_FALSE(typeService.add("spike", "light-cyan"));
        REQUIRE(typeService.add("ops", "Magenta", "Operations") == false);
        REQUIRE(typeService.isSlugValid("spike"));
        REQUIRE(typeService.find("spike").getName() == "Spike");
        REQUIRE(typeService.find("spike").getColorName() == "LIGHT_CYAN");
        REQUIRE(typeService.find("ops").getName() == "Operations");
        REQUIRE(typeService.find("ops").getColor() == MAGENTA);

        TypeService reloaded{ TypeRepository(ioService, file) };
        REQUIRE(reloaded.getSlugs().back() == "ops");
        REQUIRE(reloaded.find("spike").getColorName() == "LIGHT_CYAN");
    }

    SECTION("add: refuses default, an existing type, a bad slug, a bad color, a long name")
    {
        REQUIRE_THROWS_AS(typeService.add("default", "red"), std::invalid_argument);
        REQUIRE_THROWS_AS(typeService.add("bug", "red"), std::invalid_argument);
        REQUIRE_THROWS_AS(typeService.add("Spike", "red"), std::invalid_argument);
        REQUIRE_THROWS_AS(typeService.add("-spike", "red"), std::invalid_argument);
        REQUIRE_THROWS_AS(typeService.add("my spike", "red"), std::invalid_argument);
        REQUIRE_THROWS_AS(typeService.add(std::string(21, 'a'), "red"), std::invalid_argument);
        REQUIRE_THROWS_AS(typeService.add("spike", "orange"), std::invalid_argument);
        REQUIRE_THROWS_AS(typeService.add("spike", "dark-gray"), std::invalid_argument);
        REQUIRE_THROWS_AS(typeService.add("spike", "red", std::string(31, 'a')), std::invalid_argument);
        REQUIRE_FALSE(typeService.isSlugValid("spike"));
    }

    SECTION("remove: soft delete; the type still shows but can't be given; add brings it back")
    {
        typeService.remove("bug");
        REQUIRE_FALSE(typeService.isSlugValid("bug"));
        REQUIRE(typeService.getSlugsAsString() == "default feature quick chore external ");
        REQUIRE(typeService.find("bug").getName() == "Bug");
        REQUIRE(typeService.find("bug").getColor() == RED);
        REQUIRE(typeService.find("bug").isDeleted());
        REQUIRE(typeService.getAll().size() == 6);
        REQUIRE(typeService.getRemovableSlugs() == std::vector<std::string>{ "feature", "quick", "chore", "external" });

        TypeService reloaded{ TypeRepository(ioService, file) };
        REQUIRE_FALSE(reloaded.isSlugValid("bug"));

        // back with the new color, the name kept when none is given
        REQUIRE(typeService.add("bug", "light-red"));
        REQUIRE(typeService.isSlugValid("bug"));
        REQUIRE(typeService.find("bug").getName() == "Bug");
        REQUIRE(typeService.find("bug").getColorName() == "LIGHT_RED");
    }

    SECTION("remove: refuses default, an unknown type and a removed one")
    {
        REQUIRE_THROWS_AS(typeService.remove("default"), std::invalid_argument);
        REQUIRE_THROWS_AS(typeService.remove("task"), std::invalid_argument);
        typeService.remove("quick");
        REQUIRE_THROWS_AS(typeService.remove("quick"), std::invalid_argument);
    }

    SECTION("the usual types never take a status name: set {type} stays unambiguous")
    {
        StatusService statusService;
        for (const std::string& slug : typeService.getSlugs()) {
            REQUIRE_FALSE(statusService.isNameValid(slug));
        }
    }

    SECTION("TypeEntity: colors typed in any case, with - or _; stored row slug, name, color, deleted_at")
    {
        REQUIRE(TypeEntity::toColorName("light-blue") == "LIGHT_BLUE");
        REQUIRE(TypeEntity::toColorName("Light_Blue") == "LIGHT_BLUE");
        REQUIRE(TypeEntity::toColorName("orange").empty());
        REQUIRE(TypeEntity::toColorInput("LIGHT_BLUE") == "light-blue");
        REQUIRE(TypeEntity::COLOR_NAMES.size() == 15);

        TypeEntity type = TypeEntity::setFromVector({ "bug", "Bug", "RED", "0" });
        REQUIRE(type.getSlug() == "bug");
        REQUIRE(type.getName() == "Bug");
        REQUIRE(type.getColor() == RED);
        REQUIRE_FALSE(type.isDeleted());
        REQUIRE(TypeEntity::makeVector(type) == std::vector<std::string>{ "bug", "Bug", "RED", "0" });
        REQUIRE_THROWS_AS(TypeEntity::setFromVector({ "bug", "RED" }), std::invalid_argument);
        REQUIRE_THROWS_AS(TypeEntity::setFromVector({ "", "Bug", "RED", "0" }), std::invalid_argument);
    }

    SECTION("an unreadable line of the catalogue is skipped")
    {
        TypeRepository repository(ioService, file);
        repository.save({ TypeEntity("spike", "Spike", "CYAN") });
        std::ofstream(file, std::ios::trunc) << R"([["spike","Spike","CYAN","0"],["broken"],["ops","Ops","RED","x"]])";
        TypeService reloaded{ TypeRepository(ioService, file) };
        REQUIRE(reloaded.getSlugs() == std::vector<std::string>{ "default", "spike" });
    }

    std::filesystem::remove_all(dir);
}
