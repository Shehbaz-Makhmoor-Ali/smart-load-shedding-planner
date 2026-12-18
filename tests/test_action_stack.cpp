
#include "action_stack.h"

#include <cassert>

int main()
{
    ActionStack stack;

    // Test 1: New stack is empty.
    assert(stack.empty());
    assert(stack.size() == 0);

    // Test 2: Pop on empty stack must not change output.
    Action output{
        ActionType::SetSupply,
        99,
        88,
        77,
        66
    };

    bool popped = stack.pop(output);

    assert(!popped);
    assert(output.a == 99);
    assert(output.b == 88);
    assert(output.oldValue == 77);
    assert(output.newValue == 66);

    // Test 3: Basic push and pop.
    Action first{
        ActionType::SetSupply,
        0,
        0,
        50,
        60
    };

    Action second{
        ActionType::FailLine,
        1,
        4,
        1,
        0
    };

    stack.push(first);
    stack.push(second);

    assert(stack.size() == 2);
    assert(!stack.empty());

    assert(stack.pop(output));
    assert(output.type == ActionType::FailLine);
    assert(output.a == 1);
    assert(output.b == 4);

    assert(stack.pop(output));
    assert(output.type == ActionType::SetSupply);
    assert(output.oldValue == 50);
    assert(output.newValue == 60);

    assert(stack.empty());

    // Test 4: Push 10,000 actions and pop them in reverse order.
    for (int i = 0; i < 10000; ++i)
    {
        Action action{
            ActionType::ForcePower,
            i,
            0,
            i % 3,
            (i + 1) % 3
        };

        stack.push(action);
    }

    assert(stack.size() == 10000);

    for (int i = 9999; i >= 0; --i)
    {
        assert(stack.pop(output));

        assert(output.type == ActionType::ForcePower);
        assert(output.a == i);
        assert(output.oldValue == i % 3);
        assert(output.newValue == (i + 1) % 3);
    }

    assert(stack.empty());

    // Test 5: Clear removes all stored actions.
    stack.push(first);
    stack.push(second);

    stack.clear();

    assert(stack.empty());
    assert(stack.size() == 0);
    assert(!stack.pop(output));

    // Test 6: Stack remains usable after clear.
    stack.push(second);

    assert(stack.size() == 1);
    assert(stack.pop(output));
    assert(output.type == ActionType::FailLine);
    assert(stack.empty());

    return 0;
}
