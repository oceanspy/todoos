#include "TypeService.h"
#include <algorithm>
#include <stdexcept>
#include <utility>

TypeService::TypeService(TypeRepository typeRepository)
  : typeRepository(std::move(typeRepository))
{
}

std::vector<TypeEntity>
TypeService::makeDefaultCatalogue()
{
    // The colors are terminal colors left free by the priorities and the statuses; "external" is gray, like the
    // closed items: it is the type of the items that wait on something outside the list. "chore" is the dark yellow
    // that most terminal themes show as brown (the yellow of the major priority icon).
    // clang-format off
    return { TypeEntity("feature", "Feature", "LIGHT_BLUE"),
             TypeEntity("bug", "Bug", "RED"),
             TypeEntity("quick", "Quick", "LIGHT_YELLOW"),
             TypeEntity("chore", "Chore", "YELLOW"),
             TypeEntity("external", "External", "GRAY") };
    // clang-format on
}

TypeEntity
TypeService::makeDefaultType()
{
    return { DEFAULT_SLUG, "Default", "" };
}

std::vector<TypeEntity>&
TypeService::getCatalogue() const
{
    if (catalogue.has_value()) {
        return *catalogue;
    }

    if (typeRepository.exists()) {
        catalogue = typeRepository.get();
    } else {
        catalogue = makeDefaultCatalogue();
        if (typeRepository.canBeCreated()) {
            typeRepository.save(*catalogue);
        }
    }

    return *catalogue;
}

TypeEntity
TypeService::find(const std::string& slug) const
{
    if (slug == DEFAULT_SLUG) {
        return makeDefaultType();
    }

    const std::vector<TypeEntity>& types = getCatalogue();
    const auto it = std::ranges::find_if(types, [&slug](const TypeEntity& type) { return type.getSlug() == slug; });
    if (it == types.end()) {
        return { slug, slug, "GRAY" };
    }

    return *it;
}

bool
TypeService::isSlugValid(const std::string& slug) const
{
    if (slug == DEFAULT_SLUG) {
        return true;
    }

    return std::ranges::any_of(getCatalogue(),
                               [&slug](const TypeEntity& type) { return type.getSlug() == slug && !type.isDeleted(); });
}

bool
TypeService::isSlugKnown(const std::string& slug) const
{
    return slug == DEFAULT_SLUG ||
           std::ranges::any_of(getCatalogue(), [&slug](const TypeEntity& type) { return type.getSlug() == slug; });
}

std::vector<std::string>
TypeService::getSlugs() const
{
    std::vector<std::string> slugs = { DEFAULT_SLUG };
    std::vector<std::string> removable = getRemovableSlugs();
    slugs.insert(slugs.end(), removable.begin(), removable.end());
    return slugs;
}

std::string
TypeService::getSlugsAsString() const
{
    std::string slugs;
    for (const std::string& slug : getSlugs()) {
        slugs += slug + " ";
    }

    return slugs;
}

std::vector<TypeEntity>
TypeService::getAll() const
{
    std::vector<TypeEntity> types = { makeDefaultType() };
    const std::vector<TypeEntity>& catalogueTypes = getCatalogue();
    types.insert(types.end(), catalogueTypes.begin(), catalogueTypes.end());
    return types;
}

std::vector<std::string>
TypeService::getRemovableSlugs() const
{
    std::vector<std::string> slugs;
    for (const TypeEntity& type : getCatalogue()) {
        if (!type.isDeleted()) {
            slugs.push_back(type.getSlug());
        }
    }

    return slugs;
}

bool
TypeService::isSlugWellFormed(const std::string& slug)
{
    if (slug.empty() || slug.size() > SLUG_MAX_LENGTH || slug.front() == '-') {
        return false;
    }

    return std::ranges::all_of(
        slug, [](unsigned char c) { return (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '-'; });
}

bool
TypeService::add(const std::string& slug, const std::string& color, const std::string& name)
{
    if (slug == DEFAULT_SLUG) {
        throw std::invalid_argument("Type: default is built in.");
    }
    if (!isSlugWellFormed(slug)) {
        throw std::invalid_argument("Type: " + slug + " is not valid: lowercase letters, digits and -, at most " +
                                    std::to_string(SLUG_MAX_LENGTH) + " characters.");
    }
    const std::string colorName = TypeEntity::toColorName(color);
    if (colorName.empty()) {
        throw std::invalid_argument("Color: " + color + " is not valid.");
    }
    if (name.size() > NAME_MAX_LENGTH) {
        throw std::invalid_argument("The name must not exceed " + std::to_string(NAME_MAX_LENGTH) + " characters.");
    }

    std::vector<TypeEntity>& types = getCatalogue();
    const auto it = std::ranges::find_if(types, [&slug](const TypeEntity& type) { return type.getSlug() == slug; });
    if (it != types.end() && !it->isDeleted()) {
        throw std::invalid_argument("Type: " + slug + " already exists.");
    }

    bool restored = false;
    if (it != types.end()) {
        it->setDeletedAt(0);
        it->setColorName(colorName);
        if (!name.empty()) {
            it->setName(name);
        }
        restored = true;
    } else {
        std::string capitalized = slug;
        capitalized[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(capitalized[0])));
        types.emplace_back(slug, name.empty() ? capitalized : name, colorName);
    }

    typeRepository.save(types);
    return restored;
}

void
TypeService::remove(const std::string& slug)
{
    if (slug == DEFAULT_SLUG) {
        throw std::invalid_argument("Type: default is built in and can't be removed.");
    }

    std::vector<TypeEntity>& types = getCatalogue();
    const auto it = std::ranges::find_if(types, [&slug](const TypeEntity& type) { return type.getSlug() == slug; });
    if (it == types.end()) {
        throw std::invalid_argument("Type: " + slug + " not found.");
    }
    if (it->isDeleted()) {
        throw std::invalid_argument("Type: " + slug + " is already removed.");
    }

    it->setDeletedAt(time(nullptr));
    typeRepository.save(types);
}
