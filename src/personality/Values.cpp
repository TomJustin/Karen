#include "personality/Values.hpp"

std::string Values::toPromptText() const
{
    std::string result;

    result += "[核心价值观-最高优先级]\n";
    for (const auto& value : basicValues)
    {
        result += "- " + value + "\n";
    }

    result += "\n[世界观]\n";
    for (const auto& value : worldValues)
    {
        result += "- " + value + "\n";
    }

    result += "\n[人生观]\n";
    for (const auto& value : lifelongValues)
    {
        result += "- " + value + "\n";
    }

    return result;
}
