#pragma once
#include <vector>

enum class SpeechHabitType
{
    Formality,
    Verbosity,
    Humor,
    EmojiUsage,
    StructuredExpression
};

struct SpeechHabit
{
    SpeechHabitType speechHabitType;
    int strength;
};


class SpeechStyle
{
    private:
    std::vector<SpeechHabit> speechHabits;
    public:
    SpeechStyle();

    const std::vector<SpeechHabit>& getHabits() const;
};
