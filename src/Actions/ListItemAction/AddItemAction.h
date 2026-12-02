#ifndef ADDITEMACTION_H
#define ADDITEMACTION_H

#include "../../Command/Command.h"
#include "../../Command/CommandService.h"
#include "../../Helpers/DateHelpers.h"
#include "../../Helpers/StringHelpers.h"
#include "../../IOService/IOService.h"
#include "../../List/ListItemService.h"
#include "../../List/ListService.h"

class AddItemAction
{
  public:
    AddItemAction(IOService& ioService,
                  CommandService& commandService,
                  ListItemService& listItemService,
                  ListService& listService);
    std::string execute(Command& command, ListName& listName);

  private:
    IOService& ioService;
    CommandService& commandService;
    ListItemService& listItemService;
    ListService& listService;
    static bool isCommandIncludePriority(const std::vector<std::string>& arguments);
};

#endif // ADDITEMACTION_H
