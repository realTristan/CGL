#ifndef TESTING_POSITIONED_LINE_HPP
#define TESTING_POSITIONED_LINE_HPP

#include <shapes/line/positioned.hpp>
#include <testing/utils.hpp>

#include <utils/vector3d.hpp>
#include <utils/color.hpp>

class TestingPositionedLine
{
public:
    static int start(void)
    {
        Vec3D<GLfloat> start_position = Vec3D<GLfloat>(100, 100, 0);
        Vec3D<GLfloat> end_position = Vec3D<GLfloat>(200, 100, 0);
        PositionedLine line(start_position, end_position, WIDTH);

        return TestingUtils::show(&line);
    }

private:
    static constexpr GLfloat WIDTH = 5;
};

#endif // TESTING_POSITIONED_LINE_HPP
