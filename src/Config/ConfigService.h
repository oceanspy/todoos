#ifndef CONFIGSERVICE_H
#define CONFIGSERVICE_H

#include "../FileDataStorageRepositories/ConfigRepository.h"
#include "../IOService/IOService.h"
#include "../Init/AppInitializationInterface.h"
#include <string>
#include <vector>

class ConfigService
{
  public:
    ConfigService(IOService& ioService,
                  AppInitializationInterface& init,
                  ConfigRepository& configRepository,
                  ConfigRepository& cacheRepository);
    std::vector<ConfigEntity> get();
    std::string getValue(const std::string& key);
    bool isTrue(const std::string& key);
    ConfigEntity find(const std::string& key);
    void add(std::string key, std::string value);
    void edit(const std::string& key, std::string value);
    void editCurrentList(std::string value);
    void remove(std::string& key);
    std::filesystem::path expandTilde(const std::string& p);
    std::filesystem::path getAppDirPath();
    // The type catalogue, in the data directory so it syncs with the lists; stored like list.json. Hidden: a list
    // named "types" would use types.json
    std::filesystem::path getTypesFilePath();
    std::string getFileDataStorageType();
    std::string getDefaultSystemExtension();
    // The list saved as in use; the list a command works on is decided by CurrentList
    std::string getCurrentListNameStr();
    std::string getDefaultList();
    std::filesystem::path getListofListFilePath();
    std::filesystem::path getListFilePath(const std::string& listName);
    std::filesystem::path getListArchiveFilePath(const std::string& listName);
    std::filesystem::path getListDeleteFilePath(const std::string& listName);
    std::filesystem::path getCurrentListFilePath();
    std::filesystem::path getListArchiveFilePathFromFilePath(std::filesystem::path listFilePath);
    std::filesystem::path getListDeleteFilePathFromFilePath(std::filesystem::path listFilePath);
    std::filesystem::path getDescriptionsDirPath();

  private:
    IOService& ioService;
    AppInitializationInterface& init;
    ConfigRepository& configRepository;
    ConfigRepository& cacheRepository;
    ConfigRepository& getRepository(const std::string& key);
};

#endif // CONFIGSERVICE_H
