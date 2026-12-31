#ifndef TESTING_UTILS_HPP
#define TESTING_UTILS_HPP

#include <window/window.hpp>

#include <utils/color.hpp>

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600
#define WINDOW_TITLE "CGL OpenGL Testing"
#define WINDOW_X 500
#define WINDOW_Y 200
#define FRAMERATE 60

class TestingUtils
{
public:
    // Draw a shape in a new window. Returns the exit code
    template <typename T>
    static int show(T *shape)
    {
        Window window(WINDOW_WIDTH, WINDOW_HEIGHT, WINDOW_TITLE);

        if (!window.init())
        {
            return -1;
        }

        window.set_position(WINDOW_X, WINDOW_Y);
        TestingUtils::draw_until_closed(&window, shape);
        window.close();

        return 0;
    }

    // Draw a shape every frame, until the user closes the window
    template <typename T>
    static void draw_until_closed(Window *window, T *shape)
    {
        window->set_framerate(FRAMERATE);

        while (window->is_open())
        {
            window->clear(BLACK);
            shape->draw();
            window->display();
        }
    }
};

#endif // TESTING_UTILS_HPP
