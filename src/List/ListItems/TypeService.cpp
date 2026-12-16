#include "TypeService.h"
#include <algorithm>
#include <stdexcept>

TypeService::TypeService()
{
    make();
}

void
TypeService::make()
{
    // name, slug, color. The colors are terminal colors left free by the priorities and the statuses; "external" is
    // gray, like the closed items: it is the type of the items that wait on something outside the list. "chore" is
    // the dark yellow that most terminal themes show as brown (the yellow of the major priority icon).
    // A slug never takes a status name: "set {type}" stays unambiguous.
    // clang-format off
    types = { TypeEntity::setFromVector({ "Default", DEFAULT_SLUG, "" }),
              TypeEntity::setFromVector({ "Feature", "feature", "LIGHT_BLUE" }),
              TypeEntity::setFromVector({ "Bug", "bug", "RED" }),
              TypeEntity::setFromVector({ "Quick", "quick", "LIGHT_YELLOW" }),
              TypeEntity::setFromVector({ "Chore", "chore", "YELLOW" }),
              TypeEntity::setFromVector({ "External", "external", "GRAY" }) };
    // clang-format on
}

TypeEntity
TypeService::find(const std::string& slug) const
{
    const auto it = std::ranges::find_if(types, [&slug](const TypeEntity& type) { return type.getSlug() == slug; });
    if (it == types.end()) {
        throw std::invalid_argument("Type: " + slug + " is not valid.");
    }

    return *it;
}

bool
TypeService::isSlugValid(const std::string& slug) const
{
    return std::ranges::any_of(types, [&slug](const TypeEntity& type) { return type.getSlug() == slug; });
}

std::vector<std::string>
TypeService::getSlugs() const
{
    std::vector<std::string> slugs;
    slugs.reserve(types.size());
    for (const TypeEntity& type : types) {
        slugs.push_back(type.getSlug());
    }

    return slugs;
}

std::string
TypeService::getSlugsAsString() const
{
    std::string slugs;
    for (const TypeEntity& type : types) {
        slugs += type.getSlug() + " ";
    }

    return slugs;
}
