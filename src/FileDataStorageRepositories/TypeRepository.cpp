#include "TypeRepository.h"
#include <utility>

TypeRepository::TypeRepository(IOService& ioService, std::filesystem::path filePath)
  : serializer(ioService)
  , filePath(std::move(filePath))
{
}

bool
TypeRepository::exists() const
{
    return std::filesystem::exists(filePath);
}

bool
TypeRepository::canBeCreated() const
{
    return std::filesystem::is_directory(filePath.parent_path());
}

std::vector<TypeEntity>
TypeRepository::get()
{
    std::vector<TypeEntity> types;
    if (!exists()) {
        return types;
    }

    serializer.load(filePath);
    for (const std::vector<std::string>& row : serializer.read(0)) {
        try {
            types.push_back(TypeEntity::setFromVector(row));
        } catch (const std::exception&) {
            // an unreadable line is skipped, the others still apply
        }
    }

    return types;
}

void
TypeRepository::save(const std::vector<TypeEntity>& types)
{
    std::vector<std::vector<std::string>> rows;
    for (const TypeEntity& type : types) {
        rows.push_back(TypeEntity::makeVector(type));
    }

    serializer.load(filePath);
    serializer.write(rows);
}
