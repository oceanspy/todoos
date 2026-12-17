#ifndef TODOOS_TYPEREPOSITORY_H
#define TODOOS_TYPEREPOSITORY_H

#include "../IOService/IOService.h"
#include "../List/ListItems/TypeEntity.h"
#include "../Serializers/JsonSerializer.h"
#include <filesystem>
#include <vector>

// The type catalogue: one json file in the data directory (synced with the lists, like list.json), removed types
// included
class TypeRepository
{
  public:
    TypeRepository(IOService& ioService, std::filesystem::path filePath);
    bool exists() const;
    // True when the file can be written (its directory exists)
    bool canBeCreated() const;
    // In file order; an unreadable line is skipped
    std::vector<TypeEntity> get();
    // Replaces the whole catalogue
    void save(const std::vector<TypeEntity>& types);

  private:
    JsonSerializer serializer;
    std::filesystem::path filePath;
};

#endif // TODOOS_TYPEREPOSITORY_H
