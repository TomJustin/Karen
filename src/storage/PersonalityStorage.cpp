#include "storage/PersonalityStorage.hpp"

#include "storage/AppDataPaths.hpp"

#include <nlohmann/json.hpp>

#include <cstdint>
#include <fstream>
#include <stdexcept>
#include <utility>

namespace
{
    constexpr int kPersonalityFileVersion = 1;
    constexpr int kMinimumTraitStrength = 0;
    constexpr int kMaximumTraitStrength = 100;
}

PersonalityStorage::PersonalityStorage(std::filesystem::path filePath)
    : filePath(std::move(filePath))
{
    if (this->filePath.empty())
    {
        throw std::invalid_argument(
            "人格存储文件路径不能为空"
        );
    }
}

std::filesystem::path PersonalityStorage::getFilePathForRead() const
{
    if (!filePath.empty())
    {
        return filePath;
    }

    return KarenPaths::getDataFilePathForRead("personality.json");
}

std::filesystem::path PersonalityStorage::getFilePathForWrite() const
{
    if (!filePath.empty())
    {
        return filePath;
    }

    return KarenPaths::getDataFilePath("personality.json");
}

void PersonalityStorage::savePersonalityProfile(
    const PersonalityProfile& profile
) const
{
    const std::filesystem::path path = getFilePathForWrite();
    const std::filesystem::path parentDirectory = path.parent_path();

    if (!parentDirectory.empty())
    {
        std::error_code error;
        std::filesystem::create_directories(parentDirectory, error);

        if (error)
        {
            throw std::runtime_error(
                "无法创建人格数据目录：" + error.message()
            );
        }
    }

    nlohmann::json data;
    data["version"] = kPersonalityFileVersion;
    data["traits"] = nlohmann::json::array();

    for (const auto& trait : profile.getTraits())
    {
        data["traits"].push_back({
            {"id", trait.id},
            {"strength", trait.strength},
            {"name", trait.name},
            {"description", trait.description}
        });
    }

    std::ofstream file(
        path,
        std::ios::binary | std::ios::trunc
    );

    if (!file)
    {
        throw std::runtime_error(
            "无法打开人格文件进行保存"
        );
    }

    file << data.dump(4);
    file.close();

    if (!file)
    {
        throw std::runtime_error(
            "写入人格文件失败"
        );
    }
}

PersonalityProfile PersonalityStorage::loadPersonalityProfile() const
{
    const std::filesystem::path path = getFilePathForRead();

    std::ifstream file(path, std::ios::binary);

    if (!file)
    {
        std::error_code error;
        const bool fileExists = std::filesystem::exists(path, error);

        if (error)
        {
            throw std::runtime_error(
                "无法检查人格文件：" + error.message()
            );
        }

        if (!fileExists)
        {
            return PersonalityProfile{};
        }

        throw std::runtime_error(
            "无法打开人格文件进行读取"
        );
    }

    nlohmann::json data;

    try
    {
        file >> data;
    }
    catch (const nlohmann::json::exception& error)
    {
        throw std::runtime_error(
            "人格文件解析失败：" + std::string(error.what())
        );
    }

    if (!data.is_object() ||
        !data.contains("version") ||
        !data["version"].is_number_integer() ||
        data["version"] != kPersonalityFileVersion)
    {
        throw std::runtime_error(
            "人格文件格式无效或版本不受支持"
        );
    }

    if (!data.contains("traits") || !data["traits"].is_array())
    {
        throw std::runtime_error(
            "人格文件缺少有效的 traits 数组"
        );
    }

    PersonalityProfile profile;

    for (const auto& item : data["traits"])
    {
        if (!item.is_object() ||
            !item.contains("id") ||
            !item["id"].is_string() ||
            !item.contains("strength") ||
            !item["strength"].is_number_integer() ||
            !item.contains("name") ||
            !item["name"].is_string() ||
            !item.contains("description") ||
            !item["description"].is_string())
        {
            continue;
        }

        int strength = 0;

        if (item["strength"].is_number_unsigned())
        {
            const std::uint64_t value =
                item["strength"].get<std::uint64_t>();

            if (value > kMaximumTraitStrength)
            {
                continue;
            }

            strength = static_cast<int>(value);
        }
        else
        {
            const std::int64_t value =
                item["strength"].get<std::int64_t>();

            if (value < kMinimumTraitStrength ||
                value > kMaximumTraitStrength)
            {
                continue;
            }

            strength = static_cast<int>(value);
        }

        const PersonalityTrait trait{
            item["id"].get<std::string>(),
            strength,
            item["name"].get<std::string>(),
            item["description"].get<std::string>()
        };

        // Reuse PersonalityProfile validation. Invalid traits and duplicate
        // IDs are ignored rather than inserted into the in-memory profile.
        profile.addTrait(trait);
    }

    return profile;
}
