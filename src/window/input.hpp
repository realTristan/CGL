#ifndef WINDOW_INPUT_HPP
#define WINDOW_INPUT_HPP

#include <GLFW/glfw3.h>

#include <array>

/**
 * @brief Remembers what was pressed since the last frame. The mouse buttons and the keys
 * are both in here, since they don't have the same numbers (see Keys).
 */
class Input
{
private:
    static constexpr int NUM_OF_KEYS = GLFW_KEY_LAST + 1;

    std::array<bool, NUM_OF_KEYS> pressed_keys = {};
    double scroll = 0.0;

public:
    /**
     * @brief Forgets the last frame. Call this before getting the new events.
     */
    void start_frame()
    {
        this->pressed_keys.fill(false);
        this->scroll = 0.0;
    }

    /**
     * @brief Adds an event from GLFW.
     *
     * @param key The key or mouse button
     * @param action GLFW_PRESS, GLFW_RELEASE or GLFW_REPEAT
     */
    void add_key(int key, int action)
    {
        // Some keys don't have a number
        if (key >= 0 && key < NUM_OF_KEYS && action == GLFW_PRESS)
        {
            this->pressed_keys[key] = true;
        }
    }

    /**
     * @brief Adds a movement of the mouse wheel.
     *
     * @param amount How far it moved. Up is positive
     */
    void add_scroll(double amount)
    {
        this->scroll += amount;
    }

    /**
     * @brief Checks if a key or mouse button went down during this frame. This is only true
     * once, no matter how long it's held down.
     *
     * @param key The key or mouse button
     */
    bool was_pressed(int key) const
    {
        return key >= 0 && key < NUM_OF_KEYS && this->pressed_keys[key];
    }

    /**
     * @brief Gets how far the mouse wheel moved during this frame.
     *
     * @return The distance. Up is positive
     */
    double get_scroll() const
    {
        return this->scroll;
    }
};

#endif // WINDOW_INPUT_HPP
