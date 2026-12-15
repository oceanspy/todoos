#include "DescriptionRepository.h"
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <stdexcept>

DescriptionRepository::DescriptionRepository(std::filesystem::path descriptionsDirPath)
  : descriptionsDirPath(std::move(descriptionsDirPath))
{
}

std::filesystem::path
DescriptionRepository::getListDirPath(const ListName& listName)
{
    std::string safeList = std::filesystem::path(listName.getName()).filename().string();
    return descriptionsDirPath / safeList;
}

std::filesystem::path
DescriptionRepository::getFilePath(const std::string& itemId, const ListName& listName)
{
    std::string safeList = std::filesystem::path(listName.getName()).filename().string();
    std::string safeId = std::filesystem::path(itemId).filename().string();
    return descriptionsDirPath / safeList / (safeId + ".md");
}

int
DescriptionRepository::countLines(const std::string& itemId, const ListName& listName)
{
    std::ifstream file(getFilePath(itemId, listName), std::ios::binary);
    if (!file) {
        return 0;
    }
    int lines = 0;
    char last = '\n';
    char buffer[8192];
    while (file.read(buffer, sizeof(buffer)) || file.gcount() > 0) {
        const std::streamsize count = file.gcount();
        lines += static_cast<int>(std::count(buffer, buffer + count, '\n'));
        last = buffer[count - 1];
    }
    return last == '\n' ? lines : lines + 1;
}

bool
DescriptionRepository::exists(const std::string& itemId, const ListName& listName)
{
    return std::filesystem::exists(getFilePath(itemId, listName));
}

std::string
DescriptionRepository::load(const std::string& itemId, const ListName& listName)
{
    std::filesystem::path filePath = getFilePath(itemId, listName);

    std::ifstream file(filePath);
    if (!file.is_open()) {
        throw std::runtime_error("Could not open description file: " + filePath.string());
    }

    std::ostringstream content;
    content << file.rdbuf();
    return content.str();
}

std::vector<std::string>
DescriptionRepository::getIds(const ListName& listName)
{
    auto dirPath = getListDirPath(listName);

    std::vector<std::string> availableIdsWithDescription = {};
    if (!std::filesystem::exists(dirPath)) {
        return availableIdsWithDescription;
    }
    for (const auto& entry :
         std::filesystem::directory_iterator(dirPath, std::filesystem::directory_options::skip_permission_denied)) {
        if (entry.path().extension() != ".md") {
            continue;
        }
        availableIdsWithDescription.push_back(entry.path().stem().string());
    }

    return availableIdsWithDescription;
}

void
DescriptionRepository::remove(const std::string& itemId, const ListName& listName)
{
    std::filesystem::path filePath = getFilePath(itemId, listName);
    if (std::filesystem::exists(filePath)) {
        std::filesystem::remove(filePath);
    }
}

void
DescriptionRepository::rename(const std::string& oldItemId, const std::string& newItemId, const ListName& listName)
{
    if (oldItemId == newItemId) {
        return;
    }

    std::filesystem::path oldFilePath = getFilePath(oldItemId, listName);
    if (!std::filesystem::exists(oldFilePath)) {
        return;
    }

    std::filesystem::rename(oldFilePath, getFilePath(newItemId, listName));
}

void
DescriptionRepository::move(const std::string& itemId,
                            const ListName& listName,
                            const std::string& newItemId,
                            const ListName& newListName)
{
    std::filesystem::path oldFilePath = getFilePath(itemId, listName);
    if (!std::filesystem::exists(oldFilePath)) {
        return;
    }

    std::filesystem::path newFilePath = getFilePath(newItemId, newListName);
    std::filesystem::create_directories(newFilePath.parent_path());
    std::filesystem::rename(oldFilePath, newFilePath);
}

void
DescriptionRepository::copy(const std::string& itemId,
                            const ListName& listName,
                            const std::string& newItemId,
                            const ListName& newListName)
{
    std::filesystem::path oldFilePath = getFilePath(itemId, listName);
    if (!std::filesystem::exists(oldFilePath)) {
        return;
    }

    std::filesystem::path newFilePath = getFilePath(newItemId, newListName);
    std::filesystem::create_directories(newFilePath.parent_path());
    std::filesystem::copy_file(oldFilePath, newFilePath, std::filesystem::copy_options::overwrite_existing);
}
