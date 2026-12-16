#include "MockAppInstallation.h"

MockAppInstallation::MockAppInstallation(IOService& ioService,
                                         DataSerializerInterface& storageService,
                                         DataSerializerInterface& configStorageService,
                                         AppInitializationInterface& init)
  : ioService(ioService)
  , storageService(storageService)
  , configStorageService(configStorageService)
  , init(init)
{
}

bool
MockAppInstallation::isNew()
{
    return !std::filesystem::exists(init.getConfigFilePath());
}

void
MockAppInstallation::make()
{
    ioService.info("First launch detected.");
    ioService.print("MockAppInstallationializing program...");
    this->createDirectories();
    this->createConfigFile();
    this->createCacheFile();
    this->createListOfListFile();
    this->createListFile(init.getDefaultListName());
    this->createListFile("tempListName");
    this->createListFile("tempList2Name");
    this->populate();
    ioService.success("Program initialized.");
    ioService.print("You can adapt your settings in " + init.getConfigFilePath().string());
    ioService.info("Welcome! :-)");
}

void
MockAppInstallation::populate()
{
    std::vector<std::vector<std::string>> defaultConfigData = { { "appDirStorage", init.getAppDirPath().string() },
                                                                { "fileDataStorageType", "json" },
                                                                { "defaultList", "default" },
                                                                { "theme", "default" },
                                                                { "consoleRowMaxLength", "96" },
                                                                { "archiveWhenCompleted", "false" },
                                                                { "idRandomGenerationType", "letters" }

    };
    configStorageService.load(init.getConfigFilePath());
    configStorageService.write(defaultConfigData);

    std::vector<std::vector<std::string>> defaultCacheData = {
        { "currentList", "tempListName" },
    };
    configStorageService.load(init.getCacheFilePath());
    configStorageService.write(defaultCacheData);

    std::vector<std::vector<std::string>> defaultListofListData = {
        { "tempListName", "default", "default", "false" }, { "tempList2Name", "default", "default", "false" }
    };
    storageService.load(init.getListOfListFilePath());
    storageService.write(defaultListofListData);

    std::vector<std::vector<std::string>> defaultListData = {
        { "aaaa", "", "test 1", "normal", "default", "queued", "0", "0", "1712487259", "1712487259" },
        { "bbbb", "", "test 2", "minor", "default", "started", "1712487259", "0", "1712487272", "1712487272" }
    };
    storageService.load(init.getDefaultListFilePath());
    storageService.write(defaultListData);

    std::vector<std::vector<std::string>> tempListData = {
        { "aaaa", "", "test 1", "normal", "default", "queued", "0", "0", "1712487259", "1712487259" },
        { "bbbb", "", "test 2", "minor", "default", "started", "1712487259", "0", "1712487272", "1712487272" }
    };
    storageService.load(init.getMainDirPath() / "tempListName.json");
    storageService.write(tempListData);

    std::vector<std::vector<std::string>> temp2ListData = {
        { "cccc", "", "test 1", "normal", "default", "queued", "0", "0", "1712487259", "1712487259" },
        { "dddd", "", "test 2", "minor", "default", "started", "1712487259", "0", "1712487272", "1712487272" }
    };
    storageService.load(init.getMainDirPath() / "tempList2Name.json");
    storageService.write(temp2ListData);
}

void
MockAppInstallation::createDirectories()
{
    ioService.print(init.getHomeDir().string());
    if (!std::filesystem::exists(init.getMainDirPath())) {
        if (!std::filesystem::create_directory(init.getMainDirPath())) {
            ioService.print("Failed to create application directory");
            return;
        }
    }

    if (!std::filesystem::exists(init.getConfigDirPath())) {
        if (!std::filesystem::create_directory(init.getConfigDirPath())) {
            ioService.print("Failed to create config directory");
            return;
        }
    }

    if (!std::filesystem::exists(init.getAppDirPath())) {
        if (!std::filesystem::create_directory(init.getAppDirPath())) {
            ioService.print("Failed to create application directory");
            return;
        }
    }
}

void
MockAppInstallation::createConfigFile()
{
    std::ofstream outfile(init.getConfigFilePath(), std::ios::out | std::ios::app);
    if (!outfile.is_open()) {
        ioService.print("Failed to create application config file");
        return;
    }
    outfile.close();
}

void
MockAppInstallation::createCacheFile()
{
    std::ofstream outfile(init.getCacheFilePath(), std::ios::out | std::ios::app);
    if (!outfile.is_open()) {
        ioService.print("Failed to create application config file");
        return;
    }
    outfile.close();
}

void
MockAppInstallation::createListOfListFile()
{
    std::ofstream outfile(init.getListOfListFilePath(), std::ios::out | std::ios::app);
    if (!outfile.is_open()) {
        ioService.print("Failed to create application list of list file");
        return;
    }
    outfile.close();
}

void
MockAppInstallation::createListFile(const std::string& listName)
{
    std::filesystem::path filePaths[3];
    filePaths[0] = init.getAppDirPath() / listName;
    filePaths[0] += "." + init.getDefaultExtension();
    filePaths[1] = init.getAppDirPath() / ".archive_";
    filePaths[1] += listName;
    filePaths[1] += "." + init.getDefaultExtension();
    filePaths[2] = init.getAppDirPath() / ".del_";
    filePaths[2] += listName;
    filePaths[2] += "." + init.getDefaultExtension();
    for (const auto& filePath : filePaths) {
        std::ofstream outfile(filePath, std::ios::out | std::ios::app);
        if (!outfile.is_open()) {
            ioService.print("Failed to create default application file");
            return;
        }
        populateNewListFile(outfile);
        outfile.close();
    }
}

bool
MockAppInstallation::wipe()
{
    try {
        std::filesystem::remove_all(init.getMainDirPath());
    } catch (std::filesystem::filesystem_error& e) {
        ioService.print("Failed to wipe application directory");
        return false;
    }
    return true;
}

void
MockAppInstallation::populateNewListFile(std::ofstream& outfile)
{
    if (init.getDefaultExtension() == "json") {
        outfile << "[\n";
        outfile << "]";
    } else if (init.getDefaultExtension() == "csv") {
        outfile << "# ID,PARENT_ID,VALUE,PRIORITY,TYPE,STATUS,DUE_AT,CLOSED_AT,CREATED_AT,UPDATED_AT";
    }
}
