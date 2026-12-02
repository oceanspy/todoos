#ifndef LISTRULESERVICE_H
#define LISTRULESERVICE_H

#include "../../Config/ConfigService.h"
#include "../../Events/EventBus.h"
#include "../../FileDataStorageRepositories/ListRuleRepository.h"
#include "../../IOService/IOService.h"
#include "../ListService.h"
#include "DirListRuleMatcher.h"
#include "ListRuleContext.h"
#include "ListRuleEntity.h"
#include "ListRuleMatcherInterface.h"
#include <map>
#include <optional>
#include <string>
#include <utility>
#include <vector>

class ListRuleService
{
  public:
    ListRuleService(IOService& ioService,
                    ListRuleRepository& listRuleRepository,
                    ListService& listService,
                    ConfigService& configService);

    std::vector<ListRuleEntity> get();
    // Throws std::invalid_argument when no rule has this id
    ListRuleEntity find(const std::string& id);
    std::optional<ListRuleEntity> findByTypeAndRule(const std::string& type, const std::string& rule);

    // Adds the rule "in {value}, use {list}"; a rule with the same type and value is pointed to {list} instead.
    // Throws std::invalid_argument when the type, the value or the list is not valid.
    ListRuleEntity add(const std::string& type,
                       const std::string& value,
                       const std::string& list,
                       const ListRuleContext& context);
    void remove(const std::string& id);
    ListRuleEntity pause(const std::string& id);
    ListRuleEntity resume(const std::string& id);

    // The active, applicable rule matching the context: highest priority, then most specific, then file order
    std::optional<ListRuleEntity> findMatching(const ListRuleContext& context);
    bool matches(const ListRuleEntity& rule, const ListRuleContext& context);
    // Why a rule can't apply: "" when it can (whatever its status)
    std::string getProblem(const ListRuleEntity& rule);
    bool isApplicable(const ListRuleEntity& rule);

    bool isTypeSupported(const std::string& type);
    // Throws std::invalid_argument for an unsupported type
    ListRuleMatcherInterface& getMatcher(const std::string& type);
    // A 4-char id not used by another rule
    std::string generateId();
    // "dir:~/work" -> { "dir", "~/work" }; throws std::invalid_argument without a type
    static std::pair<std::string, std::string> parseWhen(const std::string& when);

    // Keep the rules in line with the lists; both return the number of rules changed
    int renameList(const std::string& oldListName, const std::string& newListName);
    int removeList(const std::string& listName);
    // "listRenamed" (payload: "old new") and "listRemoved" (payload: name), published by ListService
    void subscribeToEvents(EventBus& eventBus);

  private:
    IOService& ioService;
    ListRuleRepository& listRuleRepository;
    ListService& listService;
    ConfigService& configService;
    DirListRuleMatcher dirMatcher;
    std::map<std::string, ListRuleMatcherInterface*> matchers;
};

#endif // LISTRULESERVICE_H
