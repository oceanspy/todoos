#include "../../../List/Rules/DirListRuleMatcher.h"
#include <catch2/catch_test_macros.hpp>

TEST_CASE("DirListRuleMatcher", "[ListRule]")
{
    namespace fs = std::filesystem;
    fs::path home = fs::weakly_canonical(fs::temp_directory_path() / "_todoos_DirListRuleMatcherTest");
    fs::remove_all(home);
    fs::create_directories(home / "work" / "sub");
    fs::create_directories(home / "workshop");
    DirListRuleMatcher matcher;
    ListRuleContext inWork(home / "work", home);

    SECTION("expand resolves ~ from home")
    {
        REQUIRE(DirListRuleMatcher::expand("~", home) == home);
        REQUIRE(DirListRuleMatcher::expand("~/work", home) == home / "work");
        REQUIRE(DirListRuleMatcher::expand("/etc", home) == fs::path("/etc"));
        REQUIRE(DirListRuleMatcher::expand("~other", home) == fs::path("~other"));
    }

    SECTION("contract writes paths under home with ~")
    {
        REQUIRE(DirListRuleMatcher::contract(home, home) == "~");
        REQUIRE(DirListRuleMatcher::contract(home / "work", home) == "~/work");
        REQUIRE(DirListRuleMatcher::contract("/etc", home) == "/etc");
        REQUIRE(DirListRuleMatcher::contract("/etc", "") == "/etc");
    }

    SECTION("isSameOrUnder compares whole components")
    {
        REQUIRE(DirListRuleMatcher::isSameOrUnder("/a/b", "/a/b"));
        REQUIRE(DirListRuleMatcher::isSameOrUnder("/a/b/c/d", "/a/b"));
        REQUIRE(DirListRuleMatcher::isSameOrUnder("/a/b/", "/a/b"));
        REQUIRE(DirListRuleMatcher::isSameOrUnder("/a/b", "/a/b/"));
        REQUIRE(DirListRuleMatcher::isSameOrUnder("/a/b", "/"));
        REQUIRE_FALSE(DirListRuleMatcher::isSameOrUnder("/a/bc", "/a/b"));
        REQUIRE_FALSE(DirListRuleMatcher::isSameOrUnder("/a", "/a/b"));
        REQUIRE_FALSE(DirListRuleMatcher::isSameOrUnder("", "/a"));
        REQUIRE_FALSE(DirListRuleMatcher::isSameOrUnder("/a", ""));
    }

    SECTION("normalize: ~, absolute, relative and . are stored from home with ~")
    {
        REQUIRE(matcher.normalize("~/work", inWork) == "~/work");
        REQUIRE(matcher.normalize((home / "work").string(), inWork) == "~/work");
        REQUIRE(matcher.normalize((home / "work/").string(), inWork) == "~/work");
        REQUIRE(matcher.normalize(".", inWork) == "~/work");
        REQUIRE(matcher.normalize("sub", inWork) == "~/work/sub");
        REQUIRE(matcher.normalize("..", inWork) == "~");
    }

    SECTION("normalize refuses an empty value, a missing directory, a relative path without cwd")
    {
        REQUIRE_THROWS_AS(matcher.normalize("", inWork), std::invalid_argument);
        REQUIRE_THROWS_AS(matcher.normalize("~/nope", inWork), std::invalid_argument);
        ListRuleContext noCwd("", home);
        REQUIRE_THROWS_AS(matcher.normalize(".", noCwd), std::invalid_argument);
    }

    SECTION("matches the directory and its subdirectories only")
    {
        ListRuleEntity rule("ab12", "dir", "~/work", "daily");
        REQUIRE(matcher.matches(rule, ListRuleContext(home / "work", home)));
        REQUIRE(matcher.matches(rule, ListRuleContext(home / "work" / "sub", home)));
        REQUIRE_FALSE(matcher.matches(rule, ListRuleContext(home / "workshop", home)));
        REQUIRE_FALSE(matcher.matches(rule, ListRuleContext(home, home)));
        REQUIRE_FALSE(matcher.matches(rule, ListRuleContext("", home)));
    }

    SECTION("specificity is the depth of the directory")
    {
        ListRuleEntity work("ab12", "dir", "~/work", "daily");
        ListRuleEntity sub("cd34", "dir", "~/work/sub", "daily");
        REQUIRE(matcher.specificity(sub, inWork) == matcher.specificity(work, inWork) + 1);
    }

    fs::remove_all(home);
}
