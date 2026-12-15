#include "Command.h"
#include "CommandValidation.h"

#include <algorithm>
#include <string>
#include <vector>

const std::string Command::COMMAND_AUTOCOMPLETE = "__complete";

Command::Command(std::string command,
                 std::vector<std::string> arguments,
                 std::map<std::string, std::string> options,
                 std::string rawCommand)
  : command(command)
  , arguments(arguments)
  , options(options)
  , rawCommand(rawCommand)
{
}

Command
Command::createFromValidation(CommandValidation& commandValidation)
{
    Command command(commandValidation.getCommandName(),
                    commandValidation.getCommandArguments(),
                    commandValidation.getCommandOptions(),
                    commandValidation.getRawCommand());

    return command;
}

Command
Command::create(std::string command, std::vector<std::string> arguments, std::map<std::string, std::string> options)
{
    std::string rawCommand = command;

    for (const auto& arg : arguments) {
        rawCommand += " " + arg;
    }

    for (const auto& [key, value] : options) {
        rawCommand += " --" + key + " " + value;
    }

    Command self = Command(command, arguments, options, rawCommand);
    return self;
}

std::string
Command::getName()
{
    return command;
}

int
Command::countArguments()
{
    return getArguments().size();
}

std::vector<std::string>
Command::getArguments()
{
    return arguments;
}

std::map<std::string, std::string>
Command::getOptions()
{
    return options;
}

std::string
Command::getRawCommand()
{
    return rawCommand;
}

std::string
Command::getLastCommandInput()
{
    return rawCommand.substr(rawCommand.find_last_of(" ") + 1);
}

std::string
Command::getOption(const std::string& optionName)
{
    for (const auto& pair : options) {
        if (pair.first == optionName) {
            return pair.second;
        }
    }
    return "";
}

bool
Command::hasOption(const std::string& optionName)
{
    return std::ranges::any_of(options, [&optionName](const auto& option) {
        if (option.first == optionName) {
            return true;
        }

        return false;
    });
}

bool
Command::isAutocompletion()
{
    return Command::getName() == COMMAND_AUTOCOMPLETE;
}
