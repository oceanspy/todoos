#ifndef TODOOS_TYPEENTITY_H
#define TODOOS_TYPEENTITY_H

#include "../../Helpers/TerminalStyle.h"
#include <string>
#include <vector>

// A kind of item (feature, bug...). The slug identifies it (commands, items), the name is what is shown: one can be
// reworded without touching the other. "default" is the type of an item that has none: nothing is shown for it.
class TypeEntity
{
  public:
    // Shown after the title: "Feature"
    [[nodiscard]] const std::string& getName() const;
    // Typed in commands and kept on the items: "feature"
    [[nodiscard]] const std::string& getSlug() const;
    // Terminal color code of the type, "" when it has none (the default type)
    [[nodiscard]] std::string getColor() const;
    void setName(const std::string& name);
    void setSlug(const std::string& slug);
    // A color name of TerminalStyle (RED, LIGHT_BLUE...): one of the 16 terminal colors, so it follows the theme
    void setColor(const std::string& color);
    // name, slug, color
    static TypeEntity setFromVector(const std::vector<std::string>& item);

  private:
    std::string name;
    std::string slug;
    std::string color;
};

#endif // TODOOS_TYPEENTITY_H
