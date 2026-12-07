#include "CurrentList.h"

CurrentList::CurrentList(ConfigService& configService)
  : configService(configService)
{
}

CurrentList::CurrentList(ConfigService& configService, ListRuleService& listRuleService, const ListRuleContext& context)
  : configService(configService)
  , listRuleService(&listRuleService)
  , context(context)
{
}

ListName
CurrentList::determine(Command& command)
{
    std::optional<ListRuleEntity> appliedRule = getAppliedRule(command);
    return ListName(determineName(command, appliedRule),
                    determineVariant(command, appliedRule),
                    appliedRule.has_value() ? appliedRule->describeAsSource() : "");
}

std::optional<ListRuleEntity>
CurrentList::getAppliedRule(Command& command)
{
    if (command.hasOption("list") || listRuleService == nullptr || !context.has_value()) {
        return std::nullopt;
    }

    return listRuleService->findMatching(context.value());
}

std::string
CurrentList::determineName(Command& command, const std::optional<ListRuleEntity>& appliedRule)
{
    if (command.hasOption("list")) {
        return command.getOption("list");
    }
    if (appliedRule.has_value()) {
        return appliedRule->getList();
    }

    return configService.getCurrentListNameStr();
}

std::string
CurrentList::determineVariant(Command& command, const std::optional<ListRuleEntity>& appliedRule)
{
    if (command.hasOption("archived")) {
        return "archive";
    }
    if (command.hasOption("deleted")) {
        return "delete";
    }
    if (appliedRule.has_value()) {
        return appliedRule->getVariant();
    }

    return "default";
}
