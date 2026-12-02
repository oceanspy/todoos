#include "ListRuleContext.h"
#include <utility>

ListRuleContext::ListRuleContext(std::filesystem::path cwd, std::filesystem::path homeDir)
  : cwd(std::move(cwd))
  , homeDir(std::move(homeDir))
{
}

ListRuleContext
ListRuleContext::fromEnvironment(const std::filesystem::path& homeDir)
{
    std::error_code error;
    std::filesystem::path cwd = std::filesystem::current_path(error);
    if (error) {
        cwd.clear();
    }
    return { cwd, homeDir };
}

std::filesystem::path
ListRuleContext::getCwd() const
{
    return cwd;
}

std::filesystem::path
ListRuleContext::getHomeDir() const
{
    return homeDir;
}
