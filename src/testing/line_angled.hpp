#ifndef TESTING_ANGLED_LINE_HPP
#define TESTING_ANGLED_LINE_HPP

#include <shapes/line/angled.hpp>
#include <testing/utils.hpp>

#include <utils/vector3d.hpp>
#include <utils/color.hpp>

class TestingAngledLine
{
public:
    static int start(void)
    {
        Vec3D<GLfloat> start_position = Vec3D<GLfloat>(100, 400, 0);
        AngledLine line(start_position, LENGTH, ANGLE, WIDTH);

        return TestingUtils::show(&line);
    }

private:
    static constexpr GLfloat LENGTH = 100;
    static constexpr GLfloat ANGLE = -30;
    static constexpr GLfloat WIDTH = 2;
};

#endif // TESTING_ANGLED_LINE_HPP
