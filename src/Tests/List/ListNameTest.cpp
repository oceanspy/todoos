#include "../../List/ListName.h"
#include <catch2/catch_test_macros.hpp>

TEST_CASE("ListNameTest", "[ListService]")
{
    SECTION("ListName")
    {
        ListName listName = ListName("test", "default");
        REQUIRE(listName.getName() == "test");
        REQUIRE(listName.getVariant() == "default");
        REQUIRE(listName.getSource().empty());

        REQUIRE_THROWS(ListName::createVariant(listName, "unknown"));
    }

    SECTION("ListName with a source, not carried to another variant")
    {
        ListName listName = ListName("test", "default", "rule \xC2\xB7 dir: ~/work");
        REQUIRE(listName.getSource() == "rule \xC2\xB7 dir: ~/work");
        REQUIRE(ListName::createVariant(listName, "archive").getSource().empty());
    }
}
