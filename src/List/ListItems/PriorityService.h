#ifndef TODOOS_PRIORITYSERVICE_H
#define TODOOS_PRIORITYSERVICE_H

#include "PriorityEntity.h"
#include <stdexcept>
#include <string>
#include <vector>

class PriorityService
{
  public:
    PriorityService();
    enum Priority
    {
        OPTIONAL = 0,
        MINOR = 1,
        NORMAL = 2,
        MAJOR = 3,
        CRITICAL = 4
    };

    static constexpr const char* DEFAULT_NAME = "major";

    PriorityEntity find(int priorityId);
    // Current name for a legacy one (low, medium, high, urgent), any other name as is
    std::string canonicalName(const std::string& name);
    PriorityEntity getPriorityFromName(const std::string& name);
    std::vector<std::string> getPrioritiesNames();
    std::string getNamesAsString();
    bool isIdValid(int priorityId);
    bool isNameValid(const std::string& priorityName);
    int getIdFromName(const std::string& priority);
    std::string getNameFromId(int priorityId);
    bool isMax(const std::string& priorityName);
    bool isMin(const std::string& priorityName);

  private:
    std::vector<PriorityEntity> priorities;
    void make();
};

#endif // TODOOS_PRIORITYSERVICE_H
