#include "ListName.h"
#include <stdexcept>

// IMPORTANT: Do not instanciate this class directly. Use ListService.
ListName::ListName(std::string name, std::string variant, std::string source)
  : name(std::move(name))
  , variant(std::move(variant))
  , source(std::move(source))
{
}

ListName
ListName::createVariant(ListName& name, std::string variant)
{
    if (!isVariantExists(variant)) {
        throw std::invalid_argument("Unexpected error when setting up list");
    }

    return ListName(name.getName(), variant);
}

std::string
ListName::getName() const
{
    return name;
}

std::string
ListName::getVariant() const
{
    return variant;
}

std::string
ListName::getSource() const
{
    return source;
}

bool
ListName::isVariantExists(std::string& variant)
{
    if (variant == "default") {
        return true;
    } else if (variant == "archive") {
        return true;
    } else if (variant == "delete") {
        return true;
    }

    return false;
}
