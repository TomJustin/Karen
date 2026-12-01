#include "PersonalityPromptBuilder.hpp"

std::string PersonalityPromptBuilder::build(
    const Values& values,
    const PersonalityProfile& profile
) const
{
    // 1. 获取固定价值观
    std::string result = values.toPromptText();

    // 2. 获取性格特征
    const auto& traits = profile.getTraits();

    // 3. 如果存在性格特征，就追加对应章节
    if (!traits.empty())
    {
        result += "\n[性格特征]\n";

        for (const auto& trait : traits)
        {
            result += "- " + trait.name +
              "（强度：" + std::to_string(trait.strength) + "/100）\n";

            result += "  " + trait.description + "\n\n";
        }
    }

    // 4. 返回最终结果
    return result;
}