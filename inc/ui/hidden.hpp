/**
 * @file
 *
 * Declarations for the hidden menu code
 */

#pragma once

#include <stdint.h>
#include <stdbool.h>
#include <functional>

namespace ui {

enum class Input {
    UP,
    DOWN
};

extern std::function<const void()> success;

/**
 * A node for the hidden menu code
 */
struct Code {
    /**
     * The value the input must match to advance to the next node
     * 0 = up, 1 = down
     */
    Input match;

    /**
     * The next node to advance to if the input matches
     */
    Code* next;

    /**
     * The fail node to advance to if the input does not match
     */
    Code* fail;

    /**
     * Advance the node
     */
    const Code* advance(Input input) {
        if (next == nullptr) success();
        return (input == match) ? next : fail;
    }
};

}