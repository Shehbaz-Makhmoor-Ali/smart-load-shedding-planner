
#pragma once

#include <vector>

enum class ActionType
{
    SetSupply,
    FailLine,
    RepairLine,
    ForcePower
};

struct Action
{
    ActionType type;

    // Line endpoints or area ID.
    int a = 0;
    int b = 0;

    // Previous and new values.
    // ForcePower: 0 = None, 1 = ForceOn, 2 = ForceOff.
    int oldValue = 0;
    int newValue = 0;
};

class ActionStack
{
public:
    void push(const Action& action);

    // Returns false when empty.
    // If empty, 'out' must remain unchanged.
    bool pop(Action& out);

    bool empty() const;

    int size() const;

    void clear();

private:
    std::vector<Action> actions_;
};
