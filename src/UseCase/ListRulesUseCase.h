#pragma once

#include "../Command/Command.h"
#include "../IOService/IOService.h"
#include "../List/Rules/ListRuleContext.h"
#include "../List/Rules/ListRuleService.h"

// list rules [remove|pause|resume {id}]
class ListRulesUseCase
{
  public:
    ListRulesUseCase(IOService& ioService, ListRuleService& listRuleService, const ListRuleContext& context);
    void execute(Command& command);
    void show();

  private:
    IOService& ioService;
    ListRuleService& listRuleService;
    const ListRuleContext& context;
};
