#pragma once

#include "personality/PersonalityProfile.hpp"

#include <filesystem>

class PersonalityStorage
{
public:
    PersonalityStorage() = default;

    // An explicit path also allows storage tests to use an isolated file.
    explicit PersonalityStorage(std::filesystem::path filePath);

    void savePersonalityProfile(
        const PersonalityProfile& profile
    ) const;

    PersonalityProfile loadPersonalityProfile() const;

private:
    std::filesystem::path filePath;

    std::filesystem::path getFilePathForRead() const;
    std::filesystem::path getFilePathForWrite() const;
};
