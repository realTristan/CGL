#ifndef TESTING_WINDOW_CONTEXT_HPP
#define TESTING_WINDOW_CONTEXT_HPP

#include <window/window.hpp>
#include <shapes/circle.hpp>
#include <testing/utils.hpp>

#include <utils/vector3d.hpp>
#include <utils/color.hpp>

class TestingWindowContext
{
public:
    static int start(void)
    {
        WindowSettings settings = {WINDOW_WIDTH, WINDOW_HEIGHT, "Testing Window Context"};
        bool opened = Window::open_context(settings, TestingWindowContext::draw);

        return opened ? 0 : -1;
    }

private:
    // This is called when the window is open. The window closes when it returns
    static void draw(Window *window)
    {
        Vec3D<GLfloat> position = Vec3D<GLfloat>(WINDOW_WIDTH / 2.0f, WINDOW_HEIGHT / 2.0f, 0);
        Circle circle(position, RADIUS, SIDES);
        circle.set_fill_color(RED);

        TestingUtils::draw_until_closed(window, &circle);
    }

    static constexpr GLfloat RADIUS = 120;
    static constexpr GLint SIDES = 128;
};

#endif // TESTING_WINDOW_CONTEXT_HPP
