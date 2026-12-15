#include "../../../List/ListItems/PriorityEntity.h"
#include <catch2/catch_test_macros.hpp>

TEST_CASE("PriorityEntityTest", "[PriorityEntity]")
{
    SECTION("getters and setters")
    {
        PriorityEntity entity;
        entity.setId(3);
        entity.setPosition(2);
        entity.setName("normal");
        entity.setIcon("▲");
        entity.setColor("RED");

        REQUIRE(*entity.getId() == 3);
        REQUIRE(*entity.getPosition() == 2);
        REQUIRE(*entity.getName() == "normal");
        REQUIRE(*entity.getIcon() == "▲");
    }

    SECTION("default values")
    {
        PriorityEntity entity;
        REQUIRE(*entity.getId() == 0);
        REQUIRE(*entity.getPosition() == 0);
        REQUIRE(*entity.getName() == "");
        REQUIRE(*entity.getIcon() == "");
    }

    SECTION("getColor returns bash code")
    {
        PriorityEntity entity;
        entity.setColor("RED");
        REQUIRE(entity.getColor() == "\033[31m");

        entity.setColor("YELLOW");
        REQUIRE(entity.getColor() == "\033[33m");
    }

    SECTION("getColor with empty returns empty")
    {
        PriorityEntity entity;
        entity.setColor("");
        REQUIRE(entity.getColor() == "");
    }

    SECTION("setFromVector and makeVector round-trip")
    {
        std::vector<std::string> data = { "3", "2", "normal", "▲", "RED" };

        PriorityEntity entity = PriorityEntity::setFromVector(data);
        REQUIRE(*entity.getId() == 3);
        REQUIRE(*entity.getPosition() == 2);
        REQUIRE(*entity.getName() == "normal");
        REQUIRE(*entity.getIcon() == "▲");

        std::vector<std::string> vectorResult = PriorityEntity::makeVector(entity);
        REQUIRE(vectorResult[0] == "3");
        REQUIRE(vectorResult[1] == "2");
        REQUIRE(vectorResult[2] == "normal");
        REQUIRE(vectorResult[3] == "▲");
    }

    SECTION("described icon: 6th field, defaults to the icon when absent")
    {
        PriorityEntity withHollow = PriorityEntity::setFromVector({ "3", "3", "major", "▲", "YELLOW", "△" });
        REQUIRE(*withHollow.getDescribedIcon() == "△");
        REQUIRE(PriorityEntity::makeVector(withHollow)[5] == "△");

        PriorityEntity withoutHollow = PriorityEntity::setFromVector({ "3", "3", "major", "▲", "YELLOW" });
        REQUIRE(*withoutHollow.getDescribedIcon() == "▲");
    }

    SECTION("setFromName returns empty entity")
    {
        PriorityEntity entity = PriorityEntity::setFromName("normal");
        REQUIRE(*entity.getId() == 0);
        REQUIRE(*entity.getName() == "");
    }
}
