#include "personality/Principles.hpp"

std::string Principles::toPromptText() const
{
    std::string result;
    result += "[基本行为准则 - 固定规则]\n";

    for (const auto& principle : basicPrinciples)
    {
        result += "- " + principle + "\n";
    }

    return result;
}
