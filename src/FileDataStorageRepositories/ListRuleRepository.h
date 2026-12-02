#ifndef LISTRULEREPOSITORY_H
#define LISTRULEREPOSITORY_H

#include "../List/Rules/ListRuleEntity.h"
#include "../Serializers/DataSerializerInterface.h"
#include <filesystem>
#include <vector>

class ListRuleRepository
{
  public:
    ListRuleRepository(DataSerializerInterface* fileDataService, std::filesystem::path filePath);
    // In file order (the order breaks ties between rules)
    std::vector<ListRuleEntity> get();
    void create(const ListRuleEntity& rule);
    bool update(const std::string& id, const ListRuleEntity& rule);
    bool remove(const std::string& id);
    // Replaces every rule at once
    void save(const std::vector<ListRuleEntity>& rules);
    void resetCache();

  private:
    DataSerializerInterface* fileDataService;
    std::filesystem::path filePath;
    std::vector<ListRuleEntity> cacheItems;
    bool cacheLoaded = false;
};

#endif // LISTRULEREPOSITORY_H
