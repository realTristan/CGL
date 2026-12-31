#ifndef SHAPES_ANGLED_LINE_HPP
#define SHAPES_ANGLED_LINE_HPP

#include <GLFW/glfw3.h>

#include <shapes/line/line.hpp>

#include <utils/vector3d.hpp>
#include <utils/color.hpp>
#include <utils/math.h>

#include <math.h>

class AngledLine : public Line
{
private:
    static constexpr double HALF_TURN = 180; // Degrees

    GLfloat angle; // In radians
    GLfloat length = 1;

public:
    /**
     * @brief Creates a new line.
     *
     * @param start_position The start position of the line.
     * @param length The length of the line.
     * @param angle The angle of the line.
     * @param width The width of the line.
     */
    AngledLine(Vec3D<GLfloat> start_position, GLfloat length, GLfloat angle, GLfloat width = 1)
        : Line(start_position, width)
    {
        this->length = length;
        this->set_angle(angle);
    }

    /**
     * @brief Calculates the end position of the line.
     *
     * @return The end position of the line.
     */
    Vec3D<GLfloat> calculate_end_position()
    {
        Vec3D<GLfloat> start = this->get_start_position();
        GLfloat x = start.x + this->length * cos(this->angle);
        GLfloat y = start.y + this->length * sin(this->angle);

        return Vec3D<GLfloat>(x, y, start.z);
    }

    /**
     * @brief Gets the angle of the line.
     *
     * @return The angle of the line, in degrees.
     */
    GLfloat get_angle()
    {
        return this->angle * (HALF_TURN / M_PI);
    }

    /**
     * @brief Sets the angle of the line.
     *
     * @param angle The angle of the line, in degrees.
     */
    void set_angle(GLfloat angle)
    {
        this->angle = angle * (M_PI / HALF_TURN);
        this->set_end_position(this->calculate_end_position());
    }

    /**
     * @brief Sets the start position of the line. The end moves with it.
     *
     * @param start_position The start position of the line.
     */
    void set_start_position(Vec3D<GLfloat> start_position) override
    {
        Line::set_start_position(start_position);
        this->set_end_position(this->calculate_end_position());
    }
};

#endif // SHAPES_ANGLED_LINE_HPP
