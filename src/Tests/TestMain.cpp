#include <catch2/catch_test_macros.hpp>
#include <catch2/reporters/catch_reporter_event_listener.hpp>
#include <catch2/reporters/catch_reporter_registrars.hpp>
#include <clocale>
#include <iostream>
#include <sstream>

struct LocaleSetup : Catch::EventListenerBase
{
    using Catch::EventListenerBase::EventListenerBase;

    void testRunStarting(Catch::TestRunInfo const&) override
    {
        std::setlocale(LC_CTYPE, "");
        // The tests never read the terminal: a question (ioService.ask) gets an empty answer, as "no"
        static std::istringstream noInput;
        std::cin.rdbuf(noInput.rdbuf());
    }
};

CATCH_REGISTER_LISTENER(LocaleSetup)
