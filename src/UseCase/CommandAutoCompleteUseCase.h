#ifndef COMMANDAUTOCOMPLETESERVICE_H
#define COMMANDAUTOCOMPLETESERVICE_H
#include "../Command/Command.h"
#include "../Command/CommandService.h"
#include "../Helpers/DateHelpers.h"
#include "../Helpers/StringHelpers.h"
#include "../IOService/IOService.h"
#include "../List/ListItemService.h"
#include "../List/ListService.h"
#include "../List/Rules/ListRuleService.h"

class CommandAutoCompleteUseCase
{
  public:
    CommandAutoCompleteUseCase(IOService& ioService,
                               CommandService& commandService,
                               ListService& listService,
                               ListItemService& listItemService,
                               ListRuleService& listRuleService);
    bool execute(Command& command, ListName& currentList);

  protected:
    void autocompleteOptionList(Command& command, const std::string& optionName);
    void autocompleteBase();
    void autocompletePriority(const Command& firstSubCommand, std::vector<ListName>& listNames);
    // type {action}: the actions, the removable types, the colors
    void autocompleteTypeCatalogue(Command typeCommand);
    void autocompleteType(const Command& firstSubCommand, std::vector<ListName>& listNames);
    void autocompleteStatus(const Command& firstSubCommand, std::vector<ListName>& listNames);
    void autocompleteListActions(const Command& firstSubCommand, Command& command);
    // list rules [remove|pause|resume {id}]
    void autocompleteListRules(Command rulesCommand);
    void autocompleteListIndefinitely(const Command& firstSubCommand);
    void autocompleteUseList(const Command& firstSubCommand);
    void autocompleteMoveList(const Command& firstSubCommand, std::vector<ListName>& listNames);
    // add / attach: --to names a parent item, not a list
    bool isItemIdTarget(Command& command);
    // reassign: --to names a new id, nothing to suggest
    bool isReassign(Command& command);
    bool isValidListItemId(std::string id, ListName& listName);
    bool isValidDeadline(const std::string& deadline);
    void getAllLists(std::string& listString);
    void showListItemId(std::vector<ListName>& listNames);
    void autocompleteId(const Command& firstSubCommand, std::vector<ListName>& listNames);
    void autocompleteIdIndefinitely(const Command& firstSubCommand, std::vector<ListName>& listNames);
    std::string getDeadline();

  private:
    IOService& ioService;
    CommandService& commandService;
    ListService& listService;
    ListItemService& listItemService;
    ListRuleService& listRuleService;
    bool isStartOfCommand(std::string listOfCommandNames, std::string partialCommandName);
};

#endif // COMMANDAUTOCOMPLETESERVICE_H
