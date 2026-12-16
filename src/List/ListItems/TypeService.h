#ifndef TODOOS_TYPESERVICE_H
#define TODOOS_TYPESERVICE_H

#include "TypeEntity.h"
#include <string>
#include <vector>

// The types an item can have, found by their slug. Only these are accepted, a type is never created on the fly.
class TypeService
{
  public:
    TypeService();

    static constexpr const char* DEFAULT_SLUG = "default";

    // Throws for a slug that is not a type
    TypeEntity find(const std::string& slug) const;
    bool isSlugValid(const std::string& slug) const;
    std::vector<std::string> getSlugs() const;
    // "default feature bug quick chore external "
    std::string getSlugsAsString() const;

  private:
    std::vector<TypeEntity> types;
    void make();
};

#endif // TODOOS_TYPESERVICE_H
