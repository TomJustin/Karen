#pragma once

#include "PersonalityProfile.hpp"
#include "Values.hpp"
#include <string>

class PersonalityPromptBuilder
{
    private:

    public:
    std::string build(
        const Values& values,
        const PersonalityProfile& profile
    ) const;
};