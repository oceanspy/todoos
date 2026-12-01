#ifndef CURRENTLIST_H
#define CURRENTLIST_H

#include "../Command/Command.h"
#include "../Config/ConfigService.h"
#include "ListName.h"

// Decides which list a command works on, from the command options and the configuration.
// It is the single place where that decision is taken: the configuration only stores values.
class CurrentList
{
  public:
    explicit CurrentList(ConfigService& configService);
    ListName determine(Command& command);

  private:
    ConfigService& configService;
    std::string determineName(Command& command);
    static std::string determineVariant(Command& command);
};

#endif // CURRENTLIST_H
