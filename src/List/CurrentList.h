#ifndef CURRENTLIST_H
#define CURRENTLIST_H

#include "../Command/Command.h"
#include "../Config/ConfigService.h"
#include "ListName.h"
#include "Rules/ListRuleContext.h"
#include "Rules/ListRuleEntity.h"
#include "Rules/ListRuleService.h"
#include <optional>

// Decides which list a command works on, from the command options, the list rules and the configuration.
// It is the single place where that decision is taken: the configuration only stores values.
//   name:    --list > matching rule > list in use
//   variant: --archived / --deleted > variant of the rule (when a rule chose the list) > default
class CurrentList
{
  public:
    // Without rules: --list > list in use
    explicit CurrentList(ConfigService& configService);
    CurrentList(ConfigService& configService, ListRuleService& listRuleService, const ListRuleContext& context);
    ListName determine(Command& command);
    // The rule choosing the list, none when --list is given or no rule matches
    std::optional<ListRuleEntity> getAppliedRule(Command& command);
    std::string determineName(Command& command, const std::optional<ListRuleEntity>& appliedRule);
    static std::string determineVariant(Command& command, const std::optional<ListRuleEntity>& appliedRule);

  private:
    ConfigService& configService;
    ListRuleService* listRuleService = nullptr;
    std::optional<ListRuleContext> context;
};

#endif // CURRENTLIST_H
