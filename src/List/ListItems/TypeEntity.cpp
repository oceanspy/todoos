#include "TypeEntity.h"
#include <stdexcept>

const std::string&
TypeEntity::getName() const
{
    return name;
}

const std::string&
TypeEntity::getSlug() const
{
    return slug;
}

std::string
TypeEntity::getColor() const
{
    return color.empty() ? "" : TerminalStyle::getBashCode(color);
}

void
TypeEntity::setName(const std::string& name)
{
    this->name = name;
}

void
TypeEntity::setSlug(const std::string& slug)
{
    this->slug = slug;
}

void
TypeEntity::setColor(const std::string& color)
{
    this->color = color;
}

TypeEntity
TypeEntity::setFromVector(const std::vector<std::string>& item)
{
    if (item.size() != 3) {
        throw std::invalid_argument("Invalid type: expected a name, a slug and a color");
    }

    TypeEntity entity;
    entity.setName(item[0]);
    entity.setSlug(item[1]);
    entity.setColor(item[2]);
    return entity;
}
