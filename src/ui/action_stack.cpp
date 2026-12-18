
#include "action_stack.h"

void ActionStack::push(const Action& action)
{
    actions_.push_back(action);
}

bool ActionStack::pop(Action& out)
{
    if (actions_.empty())
    {
        return false;
    }

    out = actions_.back();
    actions_.pop_back();

    return true;
}

bool ActionStack::empty() const
{
    return actions_.empty();
}

int ActionStack::size() const
{
    return static_cast<int>(actions_.size());
}

void ActionStack::clear()
{
    actions_.clear();
}
