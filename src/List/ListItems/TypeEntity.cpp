#include "TypeEntity.h"
#include <algorithm>
#include <stdexcept>
#include <utility>

// clang-format off
const std::vector<std::string> TypeEntity::COLOR_NAMES = {
    "RED",     "LIGHT_RED",     "GREEN", "LIGHT_GREEN", "YELLOW", "LIGHT_YELLOW", "BLUE", "LIGHT_BLUE",
    "MAGENTA", "LIGHT_MAGENTA", "CYAN",  "LIGHT_CYAN",  "GRAY",   "LIGHT_GRAY",   "WHITE"
};
// clang-format on

TypeEntity::TypeEntity(std::string slug, std::string name, std::string colorName, time_t deletedAt)
  : slug(std::move(slug))
  , name(std::move(name))
  , colorName(std::move(colorName))
  , deletedAt(deletedAt)
{
}

const std::string&
TypeEntity::getSlug() const
{
    return slug;
}

const std::string&
TypeEntity::getName() const
{
    return name;
}

std::string
TypeEntity::getColor() const
{
    return colorName.empty() ? "" : TerminalStyle::getBashCode(colorName);
}

const std::string&
TypeEntity::getColorName() const
{
    return colorName;
}

time_t
TypeEntity::getDeletedAt() const
{
    return deletedAt;
}

bool
TypeEntity::isDeleted() const
{
    return deletedAt != 0;
}

void
TypeEntity::setName(const std::string& name)
{
    this->name = name;
}

void
TypeEntity::setColorName(const std::string& colorName)
{
    this->colorName = colorName;
}

void
TypeEntity::setDeletedAt(time_t deletedAt)
{
    this->deletedAt = deletedAt;
}

std::string
TypeEntity::toColorName(const std::string& input)
{
    std::string colorName = input;
    std::ranges::transform(colorName, colorName.begin(), [](unsigned char c) {
        return c == '-' ? '_' : static_cast<char>(std::toupper(c));
    });

    return std::ranges::find(COLOR_NAMES, colorName) != COLOR_NAMES.end() ? colorName : "";
}

std::string
TypeEntity::toColorInput(const std::string& colorName)
{
    std::string input = colorName;
    std::ranges::transform(
        input, input.begin(), [](unsigned char c) { return c == '_' ? '-' : static_cast<char>(std::tolower(c)); });
    return input;
}

TypeEntity
TypeEntity::setFromVector(const std::vector<std::string>& row)
{
    if (row.size() != 4) {
        throw std::invalid_argument("Invalid type: expected a slug, a name, a color and a deletion date");
    }
    if (row[0].empty()) {
        throw std::invalid_argument("Invalid type: the slug is empty");
    }

    return { row[0], row[1], row[2], static_cast<time_t>(std::stoll(row[3])) };
}

std::vector<std::string>
TypeEntity::makeVector(const TypeEntity& type)
{
    return { type.slug, type.name, type.colorName, std::to_string(type.deletedAt) };
}
