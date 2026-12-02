#ifndef DIRLISTRULEMATCHER_H
#define DIRLISTRULEMATCHER_H

#include "ListRuleMatcherInterface.h"
#include <filesystem>

// "dir" rule: matches the directory and all its subdirectories
class DirListRuleMatcher : public ListRuleMatcherInterface
{
  public:
    // "." or a relative path is taken from cwd, "~" from home; the directory must exist.
    // Stored with "~" when under home, so a synced rules file works on every machine.
    std::string normalize(const std::string& value, const ListRuleContext& context) override;
    bool matches(const ListRuleEntity& rule, const ListRuleContext& context) override;
    // Depth of the directory: the deepest matching rule wins
    int specificity(const ListRuleEntity& rule, const ListRuleContext& context) override;

    static std::filesystem::path expand(const std::string& path, const std::filesystem::path& homeDir);
    static std::string contract(const std::filesystem::path& path, const std::filesystem::path& homeDir);
    // Component-wise: "/a/bc" is not under "/a/b"
    static bool isSameOrUnder(const std::filesystem::path& path, const std::filesystem::path& parent);
};

#endif // DIRLISTRULEMATCHER_H
