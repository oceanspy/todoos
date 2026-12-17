#ifndef TODOOS_TYPESERVICE_H
#define TODOOS_TYPESERVICE_H

#include "../../FileDataStorageRepositories/TypeRepository.h"
#include "TypeEntity.h"
#include <optional>
#include <string>
#include <vector>

// The types an item can have, found by their slug. "default" is built in; every other type comes from the
// catalogue, which is written with the usual types the first time it is needed. Only an active type can be given;
// a removed one (soft deleted) still shows on the items that have it, and a slug the catalogue doesn't know (e.g. the
// lists synced before the catalogue) shows in gray under its slug.
class TypeService
{
  public:
    explicit TypeService(TypeRepository typeRepository);

    static constexpr const char* DEFAULT_SLUG = "default";
    static constexpr size_t SLUG_MAX_LENGTH = 20;
    static constexpr size_t NAME_MAX_LENGTH = 30;
    // What a new catalogue holds
    static std::vector<TypeEntity> makeDefaultCatalogue();

    // How the type shows: the default type, a catalogue type (removed or not), or a gray stand-in named after the slug
    TypeEntity find(const std::string& slug) const;
    // True when the type can be given to an item: default, or an active catalogue type
    bool isSlugValid(const std::string& slug) const;
    // True when the type is default or in the catalogue, removed ones included (show -T finds their items)
    bool isSlugKnown(const std::string& slug) const;
    // The types that can be given, default first
    std::vector<std::string> getSlugs() const;
    // "default feature bug quick chore external "
    std::string getSlugsAsString() const;
    // default, then the whole catalogue in file order, removed types included
    std::vector<TypeEntity> getAll() const;
    // The types that can be removed: the active catalogue types
    std::vector<std::string> getRemovableSlugs() const;

    // Adds a type to the catalogue; a removed one with this slug comes back (with this color, and this name when one
    // is given). The name defaults to the slug, capitalized. Returns true when a removed type came back.
    // Throws for an invalid slug or color, for "default", and for a type that exists already.
    bool add(const std::string& slug, const std::string& color, const std::string& name = "");
    // Soft delete: the type can't be given any more, the items that have it keep it.
    // Throws for "default", an unknown type and a type removed already.
    void remove(const std::string& slug);

    // slug: lowercase letters, digits and "-", starting with a letter or a digit, at most SLUG_MAX_LENGTH
    static bool isSlugWellFormed(const std::string& slug);

  private:
    mutable TypeRepository typeRepository;
    mutable std::optional<std::vector<TypeEntity>> catalogue;
    // Loads the catalogue once, writing the default one when there is none yet
    std::vector<TypeEntity>& getCatalogue() const;
    static TypeEntity makeDefaultType();
};

#endif // TODOOS_TYPESERVICE_H
