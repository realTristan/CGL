#ifndef TESTING_CIRCLE_HPP
#define TESTING_CIRCLE_HPP

#include <shapes/circle.hpp>
#include <testing/utils.hpp>

#include <utils/vector3d.hpp>
#include <utils/color.hpp>

class TestingCircle
{
public:
    static int start(void)
    {
        // Put the circle in the center of the window
        Vec3D<GLfloat> position = Vec3D<GLfloat>(WINDOW_WIDTH / 2.0f, WINDOW_HEIGHT / 2.0f, 0);

        Circle circle(position, RADIUS, SIDES);
        circle.set_fill_color(BLACK);
        circle.set_outline_color(WHITE);
        circle.set_outline_width(OUTLINE_WIDTH);

        return TestingUtils::show(&circle);
    }

private:
    static constexpr GLfloat RADIUS = 120;
    static constexpr GLfloat OUTLINE_WIDTH = 5;
    static constexpr GLint SIDES = 128;
};

#endif // TESTING_CIRCLE_HPP
