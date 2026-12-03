#pragma once

#include "personality/PersonalityProfile.hpp"
#include "personality/Principles.hpp"
#include "personality/Values.hpp"

#include <string>

class PersonalityPromptBuilder
{
private:
    std::string buildValues(const Values& values) const;

    std::string buildPrinciples(const Principles& principles) const;

    std::string buildPersonalityProfile(
        const PersonalityProfile& profile
    ) const;

public:
    std::string build(
        const Values& values,
        const Principles& principles,
        const PersonalityProfile& profile
    ) const;
};
