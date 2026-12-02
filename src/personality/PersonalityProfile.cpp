#include "personality/PersonalityProfile.hpp"

const std::vector<PersonalityTrait>& PersonalityProfile::getTraits() const
{
    return traits;
}

PersonalityTrait* PersonalityProfile::findTraitMutable(const std::string& id)
{
    for(auto& trait : traits)
    {
        if(trait.id == id)
            return &trait;
    }
    return nullptr;
}

const PersonalityTrait* PersonalityProfile::findTrait(const std::string& id) const
{
    for(const auto& trait : traits)
    {
        if(trait.id == id)
            return &trait;
    }
    return nullptr;
}

bool PersonalityProfile::setTraitStrength(
    const std::string& id,
    int strength
)
{
    if(strength > 100 || strength < 0)
        return false;
    PersonalityTrait* trait = findTraitMutable(id);
    if(trait != nullptr)
    {
        trait->strength = strength;
        return true;   
    }
    return false;
}

bool PersonalityProfile::addTrait(const PersonalityTrait& trait)
{
    if (trait.id.empty() || trait.name.empty())
    {
        return false;
    }

    if (trait.strength < 0 || trait.strength > 100)
    {
        return false;
    }

    if (findTrait(trait.id) != nullptr)
    {
        return false;
    }

    traits.push_back(trait);

    return true;
}

nlohmann::json PersonalityProfile::toJson() const
{
    nlohmann::json data = nlohmann::json::array();

    for (const auto& trait : traits)
    {
        // 将当前 trait 转换成 JSON 对象
        nlohmann::json traitJson;
        traitJson["id"] = trait.id;
        traitJson["strength"] = trait.strength;
        traitJson["name"] = trait.name;
        traitJson["description"] = trait.description;
        // 将 JSON 对象添加到 data
        data.push_back(traitJson);
    }

    return data;
}

bool PersonalityProfile::fromJson(const nlohmann::json& data)
{
    // 1. 检查根节点是否为数组
    if (!data.is_array())
    {
        return false;
    }

    // 2. 创建临时对象，不影响当前人格
    PersonalityProfile newProfile;

    // 3. 遍历 JSON 数组
    for (const auto& trait : data)
    {
        // 检查是否为 JSON 对象
        if (!trait.is_object())
        {
            continue;
        }

        // 检查必要字段是否存在、类型是否正确
        if (!trait.contains("id") ||
            !trait["id"].is_string() ||
            trait["id"].get<std::string>().empty() ||

            !trait.contains("name") ||
            !trait["name"].is_string() ||
            trait["name"].get<std::string>().empty() ||

            !trait.contains("strength") ||
            !trait["strength"].is_number_integer() ||
            trait["strength"] < 0 ||
            trait["strength"] > 100)
        {
            continue;
        }

        // description 是可选字段，但存在时必须是字符串
        if (trait.contains("description") &&
            !trait["description"].is_string())
        {
            continue;
        }

        // 4. 构造性格特征
        PersonalityTrait target;

        target.id = trait["id"].get<std::string>();
        target.name = trait["name"].get<std::string>();
        target.strength = trait["strength"].get<int>();

        target.description = trait.contains("description")
            ? trait["description"].get<std::string>()
            : "";

        // 5. 使用已有接口验证并添加
        newProfile.addTrait(target);
    }

    // 6. 非空数组却没有任何合法特征，拒绝替换
    if (!data.empty() && newProfile.traits.empty())
    {
        return false;
    }

    // 7. 提交新数据，替换旧数据
    traits.swap(newProfile.traits);

    return true;
}