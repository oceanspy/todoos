#ifndef TODOOS_PRIORITYENTITY_H
#define TODOOS_PRIORITYENTITY_H

#include "../../Helpers/TerminalStyle.h"
#include <string>
#include <vector>

class PriorityEntity
{
  public:
    [[nodiscard]] const int* getId() const;
    [[nodiscard]] const int* getPosition() const;
    [[nodiscard]] const std::string* getName() const;
    [[nodiscard]] const std::string* getIcon() const;
    // Hollow variant of the icon, shown for an item that has a description
    [[nodiscard]] const std::string* getDescribedIcon() const;
    [[nodiscard]] std::string getColor() const;
    void setId(int id);
    void setPosition(int position);
    void setName(std::string name);
    void setIcon(std::string icon);
    void setDescribedIcon(std::string describedIcon);
    void setColor(std::string color);
    static PriorityEntity setFromName(std::string priorityName);
    static PriorityEntity setFromVector(std::vector<std::string> item);
    static std::vector<std::string> makeVector(const PriorityEntity& priorityEntity);

  private:
    int id = 0;
    int position = 0;
    std::string name;
    std::string icon;
    std::string describedIcon;
    std::string color;
};

#endif // TODOOS_PRIORITYENTITY_H
