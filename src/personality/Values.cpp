#include "personality/Values.hpp"

std::string Values::toPromptText() const
{
    std::string result;

    result += "[Core Values - Highest Priority]\n";
    for (const auto& value : basicValues)
    {
        result += "- " + value + "\n";
    }

    result += "\n[Worldview]\n";
    for (const auto& value : worldValues)
    {
        result += "- " + value + "\n";
    }

    result += "\n[Outlook on Life]\n";
    for (const auto& value : lifelongValues)
    {
        result += "- " + value + "\n";
    }

    return result;
}
