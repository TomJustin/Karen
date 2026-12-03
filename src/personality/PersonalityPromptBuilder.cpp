#include "personality/PersonalityPromptBuilder.hpp"

std::string PersonalityPromptBuilder::buildValues(
    const Values& values
) const
{
    return values.toPromptText();
}

std::string PersonalityPromptBuilder::buildPrinciples(
    const Principles& principles
) const
{
    return principles.toPromptText();
}

std::string PersonalityPromptBuilder::buildPersonalityProfile(
    const PersonalityProfile& profile
) const
{
    const auto& traits = profile.getTraits();

    if (traits.empty())
    {
        return {};
    }

    std::string result;
    result += "\n[以下数值表示对应性格特征的体现程度,"
        "数值越高,该特征对行为和表达的影响越明显。]\n";
    result += "\n[性格特征]\n";

    for (const auto& trait : traits)
    {
        result += "- " + trait.name +
            "（强度：" + std::to_string(trait.strength) + "/100）\n";

        result += "  " + trait.description + "\n\n";
    }

    return result;
}

std::string PersonalityPromptBuilder::build(
    const Values& values,
    const Principles& principles,
    const PersonalityProfile& profile
) const
{
    std::string result;

    result += buildValues(values);
    result += buildPrinciples(principles);
    result += buildPersonalityProfile(profile);

    return result;
}
