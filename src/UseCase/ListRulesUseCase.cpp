#include "ListRulesUseCase.h"
#include "../Helpers/StringHelpers.h"
#include "../Helpers/TerminalStyle.h"
#include "../List/ListItemId.h"
#include <algorithm>

ListRulesUseCase::ListRulesUseCase(IOService& ioService,
                                   ListRuleService& listRuleService,
                                   const ListRuleContext& context)
  : ioService(ioService)
  , listRuleService(listRuleService)
  , context(context)
{
}

void
ListRulesUseCase::execute(Command& command)
{
    std::vector<std::string> arguments = command.getArguments();
    if (arguments.empty()) {
        show();
        return;
    }

    std::string action = arguments.at(0);
    if (action != "remove" && action != "pause" && action != "resume") {
        ioService.br();
        ioService.error("Unknown rules action: " + action + " (available: remove, pause, resume)");
        ioService.br();
        return;
    }
    if (arguments.size() < 2 || !ListItemId::isValidActive(arguments.at(1))) {
        ioService.br();
        ioService.error("Please provide the id of the rule, e.g. todoos list rules " + action + " ab12");
        ioService.br();
        return;
    }

    std::string id = arguments.at(1);
    try {
        ioService.br();
        if (action == "remove") {
            ListRuleEntity rule = listRuleService.find(id);
            listRuleService.remove(id);
            ioService.success("Rule " + id + " removed (" + rule.describe() + " \xE2\x86\x92 " + rule.getList() + ").");
        } else if (action == "pause") {
            ListRuleEntity rule = listRuleService.pause(id);
            ioService.success("Rule " + id + " paused (" + rule.describe() + " \xE2\x86\x92 " + rule.getList() +
                              "). Resume it: todoos list rules resume " + id);
        } else {
            ListRuleEntity rule = listRuleService.resume(id);
            ioService.success("Rule " + id + " resumed (" + rule.describe() + " \xE2\x86\x92 " + rule.getList() + ").");
        }
        ioService.br();
    } catch (const std::invalid_argument& e) {
        ioService.error(e.what());
        ioService.br();
    }
}

void
ListRulesUseCase::show()
{
    std::vector<ListRuleEntity> rules = listRuleService.get();
    ioService.br();
    if (rules.empty()) {
        ioService.info("No list rules. Add one: todoos use {list} --when dir:{path}");
        ioService.br();
        return;
    }

    std::optional<ListRuleEntity> applied = listRuleService.findMatching(context);

    std::vector<std::vector<std::string>> rows = { { "ID", "TYPE", "RULE", "LIST", "VARIANT", "PRIORITY", "STATUS" } };
    for (const ListRuleEntity& rule : rules) {
        rows.push_back({ rule.getId(),
                         rule.getType(),
                         rule.getRule(),
                         rule.getList(),
                         rule.getVariant(),
                         std::to_string(rule.getPriority()),
                         rule.getStatus() });
    }

    std::vector<std::size_t> widths(rows.front().size(), 0);
    for (const auto& row : rows) {
        for (std::size_t i = 0; i < row.size(); i++) {
            widths[i] = std::max(widths[i], row[i].size());
        }
    }

    for (std::size_t r = 0; r < rows.size(); r++) {
        std::string line = " ";
        for (std::size_t i = 0; i < rows[r].size(); i++) {
            line += rows[r][i] + std::string(widths[i] - rows[r][i].size() + 3, ' ');
        }

        if (r == 0) {
            ioService.print(StringHelpers::colorize(line, GRAY));
            continue;
        }

        const ListRuleEntity& rule = rules[r - 1];
        std::string problem = listRuleService.getProblem(rule);
        if (!problem.empty()) {
            ioService.print(StringHelpers::colorize(line + "\xE2\x9A\xA0 " + problem, RED));
        } else if (applied.has_value() && applied->getId() == rule.getId()) {
            ioService.print(StringHelpers::colorize(line + "\xE2\x86\x90 here", GREEN));
        } else if (!rule.isActive() || !listRuleService.matches(rule, context)) {
            ioService.print(StringHelpers::colorize(line, GRAY));
        } else {
            ioService.print(line);
        }
    }
    ioService.br();
}
