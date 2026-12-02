#pragma once

#include "../Command/Command.h"
#include "../Config/ConfigService.h"
#include "../IOService/IOService.h"
#include "../List/ListName.h"

class CurrentListUseCase
{
  public:
    CurrentListUseCase(IOService& ioService, ConfigService& configService);
    void execute(Command& command, ListName& currentList);

  private:
    IOService& ioService;
    ConfigService& configService;
};
