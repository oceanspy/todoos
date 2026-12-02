#ifndef LISTRULEMATCHERINTERFACE_H
#define LISTRULEMATCHERINTERFACE_H

#include "ListRuleContext.h"
#include "ListRuleEntity.h"
#include <string>

// One implementation per rule type ("dir", later "net", "vpn", ...)
class ListRuleMatcherInterface
{
  public:
    virtual ~ListRuleMatcherInterface() = default;
    // Turns the value typed by the user into the stored rule; throws std::invalid_argument when not valid
    virtual std::string normalize(const std::string& value, const ListRuleContext& context) = 0;
    virtual bool matches(const ListRuleEntity& rule, const ListRuleContext& context) = 0;
    // Among matching rules of the same priority, the most specific one wins
    virtual int specificity(const ListRuleEntity& rule, const ListRuleContext& context) = 0;
};

#endif // LISTRULEMATCHERINTERFACE_H
