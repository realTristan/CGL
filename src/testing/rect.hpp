#ifndef TESTING_RECT_HPP
#define TESTING_RECT_HPP

#include <shapes/rect.hpp>
#include <testing/utils.hpp>

#include <utils/vector3d.hpp>
#include <utils/color.hpp>

class TestingRect
{
public:
    static int start(void)
    {
        // Put the rectangle in the center of the window
        GLfloat x = (WINDOW_WIDTH - WIDTH) / 2;
        GLfloat y = (WINDOW_HEIGHT - HEIGHT) / 2;

        Rect rect(Vec3D<GLfloat>(x, y, 0), WIDTH, HEIGHT);
        rect.set_fill_color(BLUE);
        rect.set_outline_color(WHITE);
        rect.set_outline_width(OUTLINE_WIDTH);

        return TestingUtils::show(&rect);
    }

private:
    static constexpr GLfloat WIDTH = 300;
    static constexpr GLfloat HEIGHT = 200;
    static constexpr GLfloat OUTLINE_WIDTH = 10;
};

#endif // TESTING_RECT_HPP
