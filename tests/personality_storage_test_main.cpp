#include "storage/PersonalityStorage.hpp"

#include <nlohmann/json.hpp>

#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

namespace
{
    int failures = 0;
    int totalTests = 0;

    void check(bool condition, const std::string& description)
    {
        ++totalTests;

        if (condition)
        {
            std::cout << "[PASS] " << description << '\n';
        }
        else
        {
            std::cout << "[FAIL] " << description << '\n';
            ++failures;
        }
    }

    void writeJson(
        const std::filesystem::path& path,
        const nlohmann::json& data
    )
    {
        std::ofstream file(
            path,
            std::ios::binary | std::ios::trunc
        );

        file << data.dump(4);
    }
}

int main()
{
    namespace fs = std::filesystem;

    const fs::path testDirectory =
        fs::temp_directory_path() / "KarenPersonalityStorageTests";

    const fs::path filePath =
        testDirectory / "nested" / "personality.json";

    try
    {
        fs::remove_all(testDirectory);

        PersonalityStorage storage(filePath);

        // Test 1: A missing file produces an empty profile.
        const PersonalityProfile missingProfile =
            storage.loadPersonalityProfile();

        check(
            missingProfile.getTraits().empty(),
            "A missing personality file produces an empty profile"
        );

        // Test 2: Save and load multiple traits.
        PersonalityProfile originalProfile;

        const PersonalityTrait curiosity{
            "curiosity",
            80,
            "好奇心",
            "乐于探索新事物，并主动了解未知领域。"
        };

        const PersonalityTrait independence{
            "independence",
            90,
            "独立性",
            "能够独立思考，不轻易盲从。"
        };

        check(
            originalProfile.addTrait(curiosity) &&
            originalProfile.addTrait(independence),
            "Traits can be added to the profile before saving"
        );

        storage.savePersonalityProfile(originalProfile);

        check(
            fs::is_regular_file(filePath),
            "Saving creates the personality file and its parent directory"
        );

        const PersonalityProfile loadedProfile =
            storage.loadPersonalityProfile();

        check(
            loadedProfile.getTraits().size() == 2,
            "Loading restores all saved traits"
        );

        const PersonalityTrait* loadedCuriosity =
            loadedProfile.findTrait("curiosity");

        check(
            loadedCuriosity != nullptr &&
            loadedCuriosity->strength == 80 &&
            loadedCuriosity->name == "好奇心" &&
            loadedCuriosity->description ==
                "乐于探索新事物，并主动了解未知领域。",
            "Loading preserves every field of a personality trait"
        );

        check(
            loadedProfile.getTraits().size() == 2 &&
            loadedProfile.getTraits()[1].id == "independence",
            "Loading preserves trait insertion order"
        );

        // Test 3: Saving again replaces the previous profile.
        PersonalityProfile replacementProfile;

        const PersonalityTrait patience{
            "patience",
            70,
            "耐心",
            "面对复杂问题时保持耐心。"
        };

        check(
            replacementProfile.addTrait(patience),
            "A replacement trait can be added"
        );

        storage.savePersonalityProfile(replacementProfile);

        const PersonalityProfile replacedProfile =
            storage.loadPersonalityProfile();

        check(
            replacedProfile.getTraits().size() == 1 &&
            replacedProfile.findTrait("patience") != nullptr &&
            replacedProfile.findTrait("curiosity") == nullptr,
            "Saving replaces old data instead of appending to it"
        );

        // Test 4: Invalid records are skipped during loading.
        writeJson(filePath, {
            {"version", 1},
            {"traits", nlohmann::json::array({
                {
                    {"id", "valid"},
                    {"strength", 50},
                    {"name", "有效特征"},
                    {"description", "有效数据。"}
                },
                {
                    {"id", "invalid-strength"},
                    {"strength", 101},
                    {"name", "无效强度"},
                    {"description", "强度超出范围。"}
                },
                {
                    {"id", "valid"},
                    {"strength", 60},
                    {"name", "重复特征"},
                    {"description", "ID 重复。"}
                },
                {
                    {"id", ""},
                    {"strength", 50},
                    {"name", "空 ID"},
                    {"description", "ID 为空。"}
                },
                {
                    {"id", "missing-description"},
                    {"strength", 50},
                    {"name", "缺少描述"}
                },
                "not an object"
            })}
        });

        const PersonalityProfile cleanedProfile =
            storage.loadPersonalityProfile();

        check(
            cleanedProfile.getTraits().size() == 1 &&
            cleanedProfile.findTrait("valid") != nullptr,
            "Invalid, duplicate, and malformed traits are skipped"
        );

        // Test 5: Unsupported versions are rejected.
        writeJson(filePath, {
            {"version", 2},
            {"traits", nlohmann::json::array()}
        });

        bool unsupportedVersionRejected = false;

        try
        {
            storage.loadPersonalityProfile();
        }
        catch (const std::runtime_error&)
        {
            unsupportedVersionRejected = true;
        }

        check(
            unsupportedVersionRejected,
            "An unsupported file version is rejected"
        );

        // Test 6: Invalid JSON is reported instead of treated as empty data.
        {
            std::ofstream file(
                filePath,
                std::ios::binary | std::ios::trunc
            );
            file << "{ invalid json";
        }

        bool invalidJsonRejected = false;

        try
        {
            storage.loadPersonalityProfile();
        }
        catch (const std::runtime_error&)
        {
            invalidJsonRejected = true;
        }

        check(
            invalidJsonRejected,
            "Malformed JSON is reported as an error"
        );

        // Test 7: An empty profile can be saved and restored.
        PersonalityProfile emptyProfile;
        storage.savePersonalityProfile(emptyProfile);

        const PersonalityProfile restoredEmptyProfile =
            storage.loadPersonalityProfile();

        check(
            restoredEmptyProfile.getTraits().empty(),
            "An empty profile can be saved and loaded"
        );
    }
    catch (const std::exception& error)
    {
        std::cout << "[ERROR] Unexpected exception: "
                  << error.what() << '\n';
        ++failures;
    }

    std::error_code cleanupError;
    fs::remove_all(testDirectory, cleanupError);

    std::cout << "\n";
    std::cout << "Total tests: " << totalTests << '\n';
    std::cout << "Failures: " << failures << '\n';

    if (failures == 0)
    {
        std::cout << "All personality storage tests passed.\n";
        return EXIT_SUCCESS;
    }

    return EXIT_FAILURE;
}
