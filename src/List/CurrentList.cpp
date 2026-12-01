#include "CurrentList.h"

CurrentList::CurrentList(ConfigService& configService)
  : configService(configService)
{
}

ListName
CurrentList::determine(Command& command)
{
    return ListName(determineName(command), determineVariant(command));
}

std::string
CurrentList::determineName(Command& command)
{
    if (command.hasOption("list")) {
        return command.getOption("list");
    }

    return configService.getCurrentListNameStr();
}

std::string
CurrentList::determineVariant(Command& command)
{
    if (command.hasOption("archived")) {
        return "archive";
    }
    if (command.hasOption("deleted")) {
        return "delete";
    }

    return "default";
}
