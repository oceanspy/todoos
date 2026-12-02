#pragma once

#include "../Command/Command.h"
#include "../IOService/IOService.h"
#include "../List/Rules/ListRuleContext.h"
#include "../List/Rules/ListRuleService.h"

// use {list} --when {type}:{value}
class AddListRuleUseCase
{
  public:
    AddListRuleUseCase(IOService& ioService, ListRuleService& listRuleService, const ListRuleContext& context);
    void execute(Command& command);

  private:
    IOService& ioService;
    ListRuleService& listRuleService;
    const ListRuleContext& context;
};
