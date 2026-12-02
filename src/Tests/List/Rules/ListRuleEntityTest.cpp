#include "../../../List/Rules/ListRuleEntity.h"
#include <catch2/catch_test_macros.hpp>

TEST_CASE("ListRuleEntity", "[ListRule]")
{
    SECTION("a new rule is active, default variant, priority 100")
    {
        ListRuleEntity rule("ab12", "dir", "~/work", "daily");
        REQUIRE(rule.getId() == "ab12");
        REQUIRE(rule.getType() == "dir");
        REQUIRE(rule.getRule() == "~/work");
        REQUIRE(rule.getList() == "daily");
        REQUIRE(rule.getVariant() == "default");
        REQUIRE(rule.getPriority() == 100);
        REQUIRE(rule.getStatus() == "active");
        REQUIRE(rule.isActive());
    }

    SECTION("describe gives the type and the rule")
    {
        REQUIRE(ListRuleEntity("ab12", "dir", "~/work", "daily").describe() == "dir: ~/work");
    }

    SECTION("describeAsSource says what the rule matches")
    {
        REQUIRE(ListRuleEntity("ab12", "dir", "~/work", "daily").describeAsSource() == "rule \xC2\xB7 dir: ~/work");
    }

    SECTION("setFromVector reads every column")
    {
        ListRuleEntity rule =
            ListRuleEntity::setFromVector({ "ab12", "dir", "~/w", "daily", "archive", "50", "paused" });
        REQUIRE(rule.getVariant() == "archive");
        REQUIRE(rule.getPriority() == 50);
        REQUIRE(rule.getStatus() == "paused");
        REQUIRE_FALSE(rule.isActive());
    }

    SECTION("setFromVector fills missing or unreadable columns with the defaults")
    {
        ListRuleEntity rule = ListRuleEntity::setFromVector({ "ab12", "dir", "~/w", "daily" });
        REQUIRE(rule.getVariant() == "default");
        REQUIRE(rule.getPriority() == 100);
        REQUIRE(rule.getStatus() == "active");

        ListRuleEntity broken = ListRuleEntity::setFromVector({ "ab12", "dir", "~/w", "daily", "", "high", "maybe" });
        REQUIRE(broken.getVariant() == "default");
        REQUIRE(broken.getPriority() == 100);
        REQUIRE(broken.getStatus() == "active");
    }

    SECTION("setFromVector refuses a row without id, type, rule and list")
    {
        REQUIRE_THROWS_AS(ListRuleEntity::setFromVector({ "ab12", "dir", "~/w" }), std::invalid_argument);
    }

    SECTION("makeVector writes the columns in file order and round-trips")
    {
        ListRuleEntity rule("ab12", "dir", "~/work", "daily");
        rule.setPriority(7);
        rule.setStatus("paused");
        std::vector<std::string> row = ListRuleEntity::makeVector(rule);
        REQUIRE(row == std::vector<std::string>{ "ab12", "dir", "~/work", "daily", "default", "7", "paused" });
        REQUIRE(ListRuleEntity::makeVector(ListRuleEntity::setFromVector(row)) == row);
    }

    SECTION("setStatus accepts only active and paused")
    {
        ListRuleEntity rule("ab12", "dir", "~/work", "daily");
        REQUIRE_THROWS_AS(rule.setStatus("off"), std::invalid_argument);
        REQUIRE(rule.isActive());
    }
}
