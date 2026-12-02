#include "DirListRuleMatcher.h"
#include <algorithm>
#include <stdexcept>

std::filesystem::path
DirListRuleMatcher::expand(const std::string& path, const std::filesystem::path& homeDir)
{
    if (path == "~") {
        return homeDir;
    }
    if (path.rfind("~/", 0) == 0) {
        return homeDir / path.substr(2);
    }
    return path;
}

std::string
DirListRuleMatcher::contract(const std::filesystem::path& path, const std::filesystem::path& homeDir)
{
    if (homeDir.empty()) {
        return path.string();
    }
    std::filesystem::path home = homeDir.lexically_normal();
    if (path == home) {
        return "~";
    }
    if (isSameOrUnder(path, home)) {
        return "~/" + path.lexically_relative(home).string();
    }
    return path.string();
}

bool
DirListRuleMatcher::isSameOrUnder(const std::filesystem::path& path, const std::filesystem::path& parent)
{
    if (path.empty() || parent.empty()) {
        return false;
    }

    // ignore a trailing separator ("/a/b/" is "/a/b")
    auto withoutTrailing = [](const std::filesystem::path& p) {
        std::filesystem::path normal = p.lexically_normal();
        return normal.has_filename() || normal == normal.root_path() ? normal : normal.parent_path();
    };
    std::filesystem::path child = withoutTrailing(path);
    std::filesystem::path base = withoutTrailing(parent);

    auto [baseEnd, childIt] = std::mismatch(base.begin(), base.end(), child.begin(), child.end());
    return baseEnd == base.end();
}

std::string
DirListRuleMatcher::normalize(const std::string& value, const ListRuleContext& context)
{
    if (value.empty()) {
        throw std::invalid_argument("Please provide a directory, e.g. dir:~/projects or dir:.");
    }

    std::filesystem::path path = expand(value, context.getHomeDir());
    if (path.is_relative()) {
        if (context.getCwd().empty()) {
            throw std::invalid_argument("The current directory is unknown: use an absolute path.");
        }
        path = context.getCwd() / path;
    }

    std::error_code error;
    if (!std::filesystem::is_directory(path, error)) {
        throw std::invalid_argument("Directory not found: " + path.string());
    }

    path = std::filesystem::weakly_canonical(path, error).lexically_normal();
    if (!path.has_filename() && path != path.root_path()) {
        path = path.parent_path();
    }
    return contract(path, context.getHomeDir());
}

bool
DirListRuleMatcher::matches(const ListRuleEntity& rule, const ListRuleContext& context)
{
    if (context.getCwd().empty()) {
        return false;
    }

    std::error_code error;
    std::filesystem::path dir = std::filesystem::weakly_canonical(expand(rule.getRule(), context.getHomeDir()), error);
    if (error) {
        return false;
    }
    std::filesystem::path cwd = std::filesystem::weakly_canonical(context.getCwd(), error);
    if (error) {
        return false;
    }
    return isSameOrUnder(cwd, dir);
}

int
DirListRuleMatcher::specificity(const ListRuleEntity& rule, const ListRuleContext& context)
{
    std::filesystem::path dir = expand(rule.getRule(), context.getHomeDir()).lexically_normal();
    return static_cast<int>(std::distance(dir.begin(), dir.end()));
}
