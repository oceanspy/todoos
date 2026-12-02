#include "CurrentListUseCase.h"
#include <algorithm>

CurrentListUseCase::CurrentListUseCase(IOService& ioService, ConfigService& configService)
  : ioService(ioService)
  , configService(configService)
{
}

void
CurrentListUseCase::execute(Command& command, ListName& currentList)
{
    std::string name = currentList.getName();
    std::replace(name.begin(), name.end(), '_', ' ');
    ioService.print(name);
}
