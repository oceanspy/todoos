#include "../../../List/ListItems/TypeService.h"
#include "../../../Helpers/TerminalStyle.h"
#include "../../../List/ListItems/StatusService.h"
#include <catch2/catch_test_macros.hpp>
#include <stdexcept>

TEST_CASE("TypeService", "[TypeService]")
{
    TypeService typeService;

    SECTION("defined types, by slug: default, feature, bug, quick, chore, external")
    {
        REQUIRE(typeService.getSlugs() ==
                std::vector<std::string>{ "default", "feature", "bug", "quick", "chore", "external" });
        REQUIRE(typeService.getSlugsAsString() == "default feature bug quick chore external ");
    }

    SECTION("isSlugValid — only the slugs of the defined types, not their names")
    {
        for (const std::string& slug : typeService.getSlugs()) {
            REQUIRE(typeService.isSlugValid(slug));
        }
        REQUIRE_FALSE(typeService.isSlugValid("task"));
        REQUIRE_FALSE(typeService.isSlugValid(""));
        REQUIRE_FALSE(typeService.isSlugValid("Bug"));
    }

    SECTION("find — the type by its slug, with the name shown and its color (none for the default type)")
    {
        REQUIRE(typeService.find("default").getName() == "Default");
        REQUIRE(typeService.find("default").getColor().empty());
        REQUIRE(typeService.find("feature").getName() == "Feature");
        REQUIRE(typeService.find("feature").getColor() == LIGHT_BLUE);
        REQUIRE(typeService.find("bug").getName() == "Bug");
        REQUIRE(typeService.find("bug").getColor() == RED);
        REQUIRE(typeService.find("quick").getName() == "Quick");
        REQUIRE(typeService.find("quick").getColor() == LIGHT_YELLOW);
        REQUIRE(typeService.find("chore").getName() == "Chore");
        REQUIRE(typeService.find("chore").getColor() == YELLOW);
        REQUIRE(typeService.find("external").getName() == "External");
        REQUIRE(typeService.find("external").getColor() == GRAY);
    }

    SECTION("find — throws for an unknown slug, and for a name")
    {
        REQUIRE_THROWS_AS(typeService.find("task"), std::invalid_argument);
        REQUIRE_THROWS_AS(typeService.find("Feature"), std::invalid_argument);
    }

    SECTION("no slug takes a status name: set {type} stays unambiguous")
    {
        StatusService statusService;
        for (const std::string& slug : typeService.getSlugs()) {
            REQUIRE_FALSE(statusService.isNameValid(slug));
        }
    }

    SECTION("TypeEntity::setFromVector — name, slug and color, throws on a wrong size")
    {
        TypeEntity type = TypeEntity::setFromVector({ "Bug", "bug", "RED" });
        REQUIRE(type.getName() == "Bug");
        REQUIRE(type.getSlug() == "bug");
        REQUIRE(type.getColor() == RED);
        REQUIRE_THROWS_AS(TypeEntity::setFromVector({ "bug", "RED" }), std::invalid_argument);
    }
}
