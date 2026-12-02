#ifndef LISTRULEENTITY_H
#define LISTRULEENTITY_H

#include <string>
#include <vector>

// A rule choosing the list to work on from the context, e.g. "in ~/work and below, use daily".
// Stored as: id,type,rule,list,variant,priority,status
class ListRuleEntity
{
  public:
    static const std::string TYPE_DIR;
    static const std::string STATUS_ACTIVE;
    static const std::string STATUS_PAUSED;
    static const std::string DEFAULT_VARIANT;
    static const int DEFAULT_PRIORITY;

    ListRuleEntity() = default;
    ListRuleEntity(std::string id, std::string type, std::string rule, std::string list);

    [[nodiscard]] std::string getId() const;
    [[nodiscard]] std::string getType() const;
    [[nodiscard]] std::string getRule() const;
    [[nodiscard]] std::string getList() const;
    [[nodiscard]] std::string getVariant() const;
    [[nodiscard]] int getPriority() const;
    [[nodiscard]] std::string getStatus() const;
    [[nodiscard]] bool isActive() const;
    // "dir: ~/work"
    [[nodiscard]] std::string describe() const;
    // Where a list comes from: "rule · dir: ~/work"
    [[nodiscard]] std::string describeAsSource() const;

    void setId(std::string id);
    void setType(std::string type);
    void setRule(std::string rule);
    void setList(std::string list);
    void setVariant(std::string variant);
    void setPriority(int priority);
    void setStatus(std::string status);

    // Missing trailing columns (hand-edited files) fall back to the defaults
    static ListRuleEntity setFromVector(const std::vector<std::string>& row);
    static std::vector<std::string> makeVector(const ListRuleEntity& rule);

  private:
    std::string id;
    std::string type;
    std::string rule;
    std::string list;
    std::string variant = DEFAULT_VARIANT;
    int priority = DEFAULT_PRIORITY;
    std::string status = STATUS_ACTIVE;
};

#endif // LISTRULEENTITY_H
