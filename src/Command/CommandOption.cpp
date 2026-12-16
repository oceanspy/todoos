#include "CommandOption.h"
#include <algorithm>
#include <stdexcept>

CommandOption::CommandOption()
{
    populateOptions();
}

void
CommandOption::populateOptions()
{
    options["l"] = "list";
    options["p"] = "priority";
    options["s"] = "status";
    options["A"] = "archived";
    options["D"] = "deleted";
    options["d"] = "described";
    options["f"] = "force";
    options["h"] = "help";
    options["v"] = "version";
    options["c"] = "config";
    options["x"] = "deadline";
    options["Q"] = "no-quit";
    options["t"] = "to";
    options["F"] = "force-permanently";
    options["a"] = "attached";
    options["i"] = "id";
    options["C"] = "create-attached-from-list";
    options["w"] = "when";
    options["T"] = "type";
}

bool
CommandOption::isValidOption(const std::string& arg)
{
    // Check if myString is a key
    if (options.find(arg) != options.end()) {
        return true;
    }
    // Check if myString is a value
    for (const auto& pair : options) {
        if (pair.second == arg) {
            return true;
        }
    }

    return false;
}

bool
CommandOption::isOptionWithValue(const std::string& arg)
{
    if (shortToLongOption(arg) == "list") {
        return true;
    } else if (shortToLongOption(arg) == "priority") {
        return true;
    } else if (shortToLongOption(arg) == "status") {
        return true;
    } else if (shortToLongOption(arg) == "deadline") {
        return true;
    } else if (shortToLongOption(arg) == "to") {
        return true;
    } else if (shortToLongOption(arg) == "id") {
        return true;
    } else if (shortToLongOption(arg) == "create-attached-from-list") {
        return true;
    } else if (shortToLongOption(arg) == "when") {
        return true;
    } else if (shortToLongOption(arg) == "type") {
        return true;
    }

    return false;
}

std::string
CommandOption::shortToLongOption(const std::string& shortOption)
{
    for (const auto& pair : options) {
        if (pair.first == shortOption) {
            return pair.second;
        }
    }

    return shortOption;
}

std::string
CommandOption::getLongOptionName(const std::string& arg)
{
    if (isValidOption(arg)) {
        if (isShortOption(arg)) {
            return shortToLongOption(arg);
        }
        return arg;
    }

    throw std::invalid_argument("Option " + arg + " is not valid");
}

bool
CommandOption::isShortOption(const std::string& arg)
{
    if (options.find(arg) != options.end()) {
        return true;
    }

    return false;
}

bool
CommandOption::isLongOption(const std::string& arg)
{
    return std::ranges::any_of(options, [&arg](const auto& option) { return option.second == arg; });
}

std::string
CommandOption::getShortNamesAsString()
{
    std::string names;
    for (const auto& [shortName, longName] : options) {
        if (!names.empty()) {
            names += " ";
        }
        names += "-" + shortName;
    }
    return names;
}

std::string
CommandOption::getLongNamesAsString()
{
    std::string names;
    for (const auto& [shortName, longName] : options) {
        if (!names.empty()) {
            names += " ";
        }
        names += "--" + longName;
    }
    return names;
}
