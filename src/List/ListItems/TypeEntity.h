#ifndef TODOOS_TYPEENTITY_H
#define TODOOS_TYPEENTITY_H

#include "../../Helpers/TerminalStyle.h"
#include <ctime>
#include <string>
#include <vector>

// A kind of item (feature, bug...). The slug identifies it (commands, items), the name is what is shown: one can be
// reworded without touching the other. "default" is the type of an item that has none: nothing is shown for it.
// A removed type is kept (deletedAt set): it can't be given any more, the items that have it still show it.
class TypeEntity
{
  public:
    TypeEntity() = default;
    TypeEntity(std::string slug, std::string name, std::string colorName, time_t deletedAt = 0);

    // Typed in commands and kept on the items: "feature"
    [[nodiscard]] const std::string& getSlug() const;
    // Shown after the title: "Feature"
    [[nodiscard]] const std::string& getName() const;
    // Terminal color code of the type, "" when it has none (the default type)
    [[nodiscard]] std::string getColor() const;
    // As stored: LIGHT_BLUE, "" for none
    [[nodiscard]] const std::string& getColorName() const;
    [[nodiscard]] time_t getDeletedAt() const;
    [[nodiscard]] bool isDeleted() const;
    void setName(const std::string& name);
    // A color name of COLOR_NAMES
    void setColorName(const std::string& colorName);
    void setDeletedAt(time_t deletedAt);

    // The 16 standard terminal colors (but black), so a type follows the terminal theme
    static const std::vector<std::string> COLOR_NAMES;
    // "light-blue", "Light_Blue", "LIGHT_BLUE" -> "LIGHT_BLUE"; "" when it is not one of COLOR_NAMES
    static std::string toColorName(const std::string& input);
    // LIGHT_BLUE -> light-blue: how a color is typed and shown
    static std::string toColorInput(const std::string& colorName);

    // Stored row: slug, name, color, deleted_at
    static TypeEntity setFromVector(const std::vector<std::string>& row);
    static std::vector<std::string> makeVector(const TypeEntity& type);

  private:
    std::string slug;
    std::string name;
    std::string colorName;
    time_t deletedAt = 0;
};

#endif // TODOOS_TYPEENTITY_H
