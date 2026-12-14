#include "../../List/ListCountSummary.h"
#include "../../List/ListItems/PriorityService.h"
#include "../../List/ListItems/StatusService.h"
#include <catch2/catch_test_macros.hpp>

TEST_CASE("ListCountSummary", "[ListCountSummary]")
{
    SECTION("direct fields default to 0")
    {
        ListCountSummary summary;
        REQUIRE(summary.total == 0);
        REQUIRE(summary.archived == 0);
        REQUIRE(summary.delivered == 0);
        REQUIRE(summary.cancelled == 0);
        REQUIRE(summary.deleted == 0);
    }

    SECTION("getStatus returns 0 for unknown key")
    {
        ListCountSummary summary;
        REQUIRE(summary.getStatus(StatusService::QUEUED) == 0);
        REQUIRE(summary.getStatus(StatusService::COMPLETED) == 0);
        REQUIRE(summary.getStatus(999) == 0);
    }

    SECTION("addStatus increments the right key")
    {
        ListCountSummary summary;
        summary.addStatus(StatusService::QUEUED);
        summary.addStatus(StatusService::QUEUED);
        summary.addStatus(StatusService::STARTED);

        REQUIRE(summary.getStatus(StatusService::QUEUED) == 2);
        REQUIRE(summary.getStatus(StatusService::STARTED) == 1);
        REQUIRE(summary.getStatus(StatusService::PAUSED) == 0);
    }

    SECTION("getStatus returns correct count after multiple adds")
    {
        ListCountSummary summary;
        for (int i = 0; i < 5; i++) {
            summary.addStatus(StatusService::TRIAGED);
        }
        REQUIRE(summary.getStatus(StatusService::TRIAGED) == 5);
    }

    SECTION("getPriority returns 0 for unknown key")
    {
        ListCountSummary summary;
        REQUIRE(summary.getPriority(PriorityService::OPTIONAL) == 0);
        REQUIRE(summary.getPriority(PriorityService::CRITICAL) == 0);
        REQUIRE(summary.getPriority(999) == 0);
    }

    SECTION("addPriority increments the right key")
    {
        ListCountSummary summary;
        summary.addPriority(PriorityService::NORMAL);
        summary.addPriority(PriorityService::NORMAL);
        summary.addPriority(PriorityService::CRITICAL);

        REQUIRE(summary.getPriority(PriorityService::NORMAL) == 2);
        REQUIRE(summary.getPriority(PriorityService::CRITICAL) == 1);
        REQUIRE(summary.getPriority(PriorityService::OPTIONAL) == 0);
    }

    SECTION("getPriority returns correct count after multiple adds")
    {
        ListCountSummary summary;
        for (int i = 0; i < 3; i++) {
            summary.addPriority(PriorityService::MAJOR);
        }
        REQUIRE(summary.getPriority(PriorityService::MAJOR) == 3);
    }

    SECTION("status and priority maps do not interfere with each other")
    {
        // COMPLETED=6 has no matching priority value; LOW=0 has no matching status value
        // This ensures cross-map lookups always find 0
        ListCountSummary summary;
        summary.addStatus(StatusService::COMPLETED);
        summary.addPriority(PriorityService::OPTIONAL);

        REQUIRE(summary.getStatus(StatusService::COMPLETED) == 1);
        REQUIRE(summary.getPriority(PriorityService::OPTIONAL) == 1);
        REQUIRE(summary.getStatus(PriorityService::OPTIONAL) == 0);
        REQUIRE(summary.getPriority(StatusService::COMPLETED) == 0);
    }

    SECTION("all status keys are independent")
    {
        ListCountSummary summary;
        summary.addStatus(StatusService::QUEUED);
        summary.addStatus(StatusService::STARTED);
        summary.addStatus(StatusService::TRIAGED);
        summary.addStatus(StatusService::PAUSED);
        summary.addStatus(StatusService::BLOCKED);
        summary.addStatus(StatusService::COMPLETED);
        summary.addStatus(StatusService::CANCELLED);

        REQUIRE(summary.getStatus(StatusService::QUEUED) == 1);
        REQUIRE(summary.getStatus(StatusService::STARTED) == 1);
        REQUIRE(summary.getStatus(StatusService::TRIAGED) == 1);
        REQUIRE(summary.getStatus(StatusService::PAUSED) == 1);
        REQUIRE(summary.getStatus(StatusService::BLOCKED) == 1);
        REQUIRE(summary.getStatus(StatusService::COMPLETED) == 1);
        REQUIRE(summary.getStatus(StatusService::CANCELLED) == 1);
    }

    SECTION("all priority keys are independent")
    {
        ListCountSummary summary;
        summary.addPriority(PriorityService::OPTIONAL);
        summary.addPriority(PriorityService::MINOR);
        summary.addPriority(PriorityService::NORMAL);
        summary.addPriority(PriorityService::MAJOR);
        summary.addPriority(PriorityService::CRITICAL);

        REQUIRE(summary.getPriority(PriorityService::OPTIONAL) == 1);
        REQUIRE(summary.getPriority(PriorityService::MINOR) == 1);
        REQUIRE(summary.getPriority(PriorityService::NORMAL) == 1);
        REQUIRE(summary.getPriority(PriorityService::MAJOR) == 1);
        REQUIRE(summary.getPriority(PriorityService::CRITICAL) == 1);
    }
}
