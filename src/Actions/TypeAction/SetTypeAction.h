#ifndef TODOOS_SETTYPEACTION_H
#define TODOOS_SETTYPEACTION_H

#include "../../Command/Command.h"
#include "../../IOService/IOService.h"
#include "../../List/ListItemService.h"

// set {type} --to {ids}
class SetTypeAction
{
  public:
    SetTypeAction(IOService& ioService, ListItemService& listItemService);
    void execute(Command& command, ListName& listName);

  private:
    IOService& ioService;
    ListItemService& listItemService;
};

#endif // TODOOS_SETTYPEACTION_H
