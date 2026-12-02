#ifndef LISTRULECONTEXT_H
#define LISTRULECONTEXT_H

#include <filesystem>

// What the rules look at to choose a list. Later: network name, VPN, ...
class ListRuleContext
{
  public:
    ListRuleContext(std::filesystem::path cwd, std::filesystem::path homeDir);
    // The real environment; an unreadable working directory gives an empty cwd (no dir rule matches)
    static ListRuleContext fromEnvironment(const std::filesystem::path& homeDir);
    [[nodiscard]] std::filesystem::path getCwd() const;
    [[nodiscard]] std::filesystem::path getHomeDir() const;

  private:
    std::filesystem::path cwd;
    std::filesystem::path homeDir;
};

#endif // LISTRULECONTEXT_H
