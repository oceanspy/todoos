#include "../../Command/CommandService.h"
#include <catch2/catch_test_macros.hpp>

TEST_CASE("CommandService Tests", "[CommandService]")
{
    SECTION("Check if command has subcommand")
    {
        CommandRegistry commandList;
        CommandShortcut commandShortcutService = CommandShortcut();
        CommandOption commandOption = CommandOption();
        auto commandService = CommandService(commandList, commandOption);
        Command command1("ls", {}, {});
        Command command2("ls", { "-l", "file.txt" }, {});
        REQUIRE(commandService.hasSubCommand(command1) == false);
        REQUIRE(commandService.hasSubCommand(command2) == true);
    }

    SECTION("Get subcommand")
    {
        CommandRegistry commandList;
        CommandShortcut commandShortcutService = CommandShortcut();
        CommandOption commandOption = CommandOption();
        auto commandService = CommandService(commandList, commandOption);
        Command command1("__complete", {}, {});
        Command command2("__complete", { "add", "test" }, {});
        Command command3("__complete", { "priority", "aaaa", "normal" }, {});
        Command command4("__complete", { "add", "test" }, { { "list", "test" } });
        Command command5("__complete", { "priority", "aaaa", "normal" }, { { "list", "test" } });
        REQUIRE(commandService.hasSubCommand(command1) == false);
        REQUIRE(commandService.hasSubCommand(command2) == true);
        REQUIRE(commandService.getSubCommand(command1).getName() == "");
        REQUIRE(commandService.getSubCommand(command2).getName() == "add");
        REQUIRE(commandService.getSubCommand(command2).getArguments() == std::vector<std::string>{ "test" });
        REQUIRE(commandService.getSubCommand(command2).getOptions().empty() == true);
        REQUIRE(commandService.getSubCommand(command3).getName() == "priority");
        REQUIRE(commandService.getSubCommand(command3).getArguments() == std::vector<std::string>{ "aaaa", "normal" });
        REQUIRE(commandService.getSubCommand(command3).getOptions().empty() == true);
        REQUIRE(commandService.getSubCommand(command4).getName() == "add");
        REQUIRE(commandService.getSubCommand(command4).getArguments() == std::vector<std::string>{ "test" });
        REQUIRE(commandService.getSubCommand(command4).getOptions() ==
                std::map<std::string, std::string>{ { "list", "test" } });
        REQUIRE(commandService.getSubCommand(command5).getName() == "priority");
        REQUIRE(commandService.getSubCommand(command5).getArguments() == std::vector<std::string>{ "aaaa", "normal" });
        REQUIRE(commandService.getSubCommand(command5).getOptions() ==
                std::map<std::string, std::string>{ { "list", "test" } });
    }
}
