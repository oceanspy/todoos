#include "AddListRuleUseCase.h"

AddListRuleUseCase::AddListRuleUseCase(IOService& ioService,
                                       ListRuleService& listRuleService,
                                       const ListRuleContext& context)
  : ioService(ioService)
  , listRuleService(listRuleService)
  , context(context)
{
}

void
AddListRuleUseCase::execute(Command& command)
{
    if (command.getArguments().empty()) {
        ioService.br();
        ioService.error("Please provide the list to use, e.g. todoos use daily --when dir:~/projects");
        ioService.br();
        return;
    }

    std::string list = command.getArguments().at(0);
    try {
        auto [type, value] = ListRuleService::parseWhen(command.getOption("when"));
        std::optional<ListRuleEntity> previous =
            listRuleService.findByTypeAndRule(type, listRuleService.getMatcher(type).normalize(value, context));
        ListRuleEntity rule = listRuleService.add(type, value, list, context);

        ioService.br();
        if (previous.has_value()) {
            ioService.success("Rule " + rule.getId() + " updated: " + rule.describe() + " \xE2\x86\x92 " + list +
                              " (was " + previous->getList() + ").");
        } else {
            ioService.success("Rule " + rule.getId() + " added: " + rule.describe() + " \xE2\x86\x92 " + list + ".");
        }
        ioService.info("See all rules: todoos list rules");
        ioService.br();
    } catch (const std::invalid_argument& e) {
        ioService.br();
        ioService.error(e.what());
        ioService.br();
    }
}
