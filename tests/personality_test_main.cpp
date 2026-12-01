#include "personality/PersonalityProfile.hpp"

#include <cstdlib>
#include <iostream>
#include <string>

namespace
{
    int failures = 0;

    void check(bool condition, const std::string& description)
    {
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
}

int main()
{
    PersonalityProfile profile;

    check(profile.getTraits().empty(),
          "A new profile starts with no personality traits");

    const PersonalityTrait curiosity{
        "curiosity",
        80,
        "好奇心",
        "乐于探索新事物，并主动了解未知领域。"
    };

    check(profile.addTrait(curiosity),
          "A valid personality trait can be added");

    const PersonalityTrait* found = profile.findTrait("curiosity");
    check(found != nullptr,
          "A trait can be found by its ID");

    if (found != nullptr)
    {
        check(found->strength == 80,
              "The stored trait keeps its initial strength");
        check(found->name == "好奇心",
              "The stored trait keeps its name");
    }

    check(profile.getTraits().size() == 1,
          "The profile contains exactly one trait after insertion");

    check(!profile.addTrait(curiosity),
          "A duplicate trait ID is rejected");

    const PersonalityTrait emptyId{
        "",
        50,
        "无效特征",
        "ID 为空"
    };
    check(!profile.addTrait(emptyId),
          "A trait with an empty ID is rejected");

    const PersonalityTrait emptyName{
        "empty-name",
        50,
        "",
        "名称为空"
    };
    check(!profile.addTrait(emptyName),
          "A trait with an empty name is rejected");

    const PersonalityTrait tooStrong{
        "too-strong",
        101,
        "强度越界",
        "强度超过 100"
    };
    check(!profile.addTrait(tooStrong),
          "A trait with strength above 100 is rejected");

    const PersonalityTrait tooWeak{
        "too-weak",
        -1,
        "负强度",
        "强度小于 0"
    };
    check(!profile.addTrait(tooWeak),
          "A trait with strength below 0 is rejected");

    const PersonalityTrait minimumStrength{
        "minimum",
        0,
        "最低强度",
        "边界测试"
    };
    const PersonalityTrait maximumStrength{
        "maximum",
        100,
        "最高强度",
        "边界测试"
    };
    check(profile.addTrait(minimumStrength),
          "Strength 0 is accepted");
    check(profile.addTrait(maximumStrength),
          "Strength 100 is accepted");

    check(profile.setTraitStrength("curiosity", 65),
          "The strength of an existing trait can be updated");

    found = profile.findTrait("curiosity");
    check(found != nullptr && found->strength == 65,
          "The updated strength is stored correctly");

    check(!profile.setTraitStrength("missing", 50),
          "Updating a nonexistent trait fails");

    check(!profile.setTraitStrength("curiosity", -1),
          "Updating to a negative strength is rejected");
    check(!profile.setTraitStrength("curiosity", 101),
          "Updating to a strength above 100 is rejected");

    found = profile.findTrait("curiosity");
    check(found != nullptr && found->strength == 65,
          "Rejected updates do not change the existing strength");

    const PersonalityProfile& readOnlyProfile = profile;
    check(readOnlyProfile.getTraits().size() == 3,
          "The public getter can be used through a const profile");

    std::cout << "\n";
    if (failures == 0)
    {
        std::cout << "All personality profile tests passed.\n";
        return EXIT_SUCCESS;
    }

    std::cout << failures << " test(s) failed.\n";
    return EXIT_FAILURE;
}
