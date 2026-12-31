#ifndef SHAPES_CIRCLE_HPP
#define SHAPES_CIRCLE_HPP

#include <GLFW/glfw3.h>

#include <shapes/common/shape.hpp>
#include <shapes/common/vertices3d.hpp>

#include <utils/vector2d.hpp>
#include <utils/vector3d.hpp>
#include <utils/math.h>

#include <math.h>
#include <algorithm>

/**
 * @brief A class that represents a circle. Its position is the center.
 */
class Circle : public Shape
{
private:
    static constexpr GLint MIN_SIDES = 3;

    // The center, and the first side again so that the circle is closed
    static constexpr GLint EXTRA_VERTICES = 2;

    GLint sides;
    GLfloat radius;

    /**
     * @brief Gets one of the corners in between the sides.
     *
     * @param side The side that it belongs to
     * @param distance How far it is from the center
     */
    Vertex3D get_corner(int side, GLfloat distance)
    {
        Vec3D<GLfloat> center = this->get_position();
        double angle = side * 2 * M_PI / this->sides;
        GLfloat x = center.x + distance * cos(angle);
        GLfloat y = center.y + distance * sin(angle);

        return Vertex3D(x, y, center.z);
    }

    /**
     * @brief Adds the vertices of the outline. It's a strip that goes back to the first corner,
     * and every corner has a vertex on the outside and one on the inside.
     */
    void add_outline(Vertices3D *vertices)
    {
        // The corners are further from the center than the middle of the sides
        GLfloat half_width = this->get_outline_width() / 2 / cos(M_PI / this->sides);
        GLfloat outside = this->radius + half_width;
        GLfloat inside = std::max(this->radius - half_width, 0.0f);

        for (int i = 0; i <= this->sides; i++)
        {
            vertices->push_back(this->get_corner(i, outside));
            vertices->push_back(this->get_corner(i, inside));
        }
    }

protected:
    Vertices3D create_vertices() override
    {
        // The first vertex is the center
        int count = this->get_num_of_vertices();
        Vertices3D vertices(count, this->get_position());

        for (int i = 1; i < count; i++)
        {
            vertices.set(i, this->get_corner(i, this->radius));
        }

        if (this->get_outline_width() > 0)
        {
            this->add_outline(&vertices);
        }

        return vertices;
    }

    void draw_fill() override
    {
        glDrawArrays(GL_TRIANGLE_FAN, 0, this->get_num_of_vertices());
    }

    void draw_outline() override
    {
        // This isn't made of lines, since OpenGL limits how thick those can be, and draws them
        // thinner on high DPI screens
        glDrawArrays(GL_TRIANGLE_STRIP, this->get_num_of_vertices(), (this->sides + 1) * 2);
    }

public:
    /**
     * @brief Creates a new circle.
     *
     * @param position The position of the circle.
     * @param radius The radius of the circle.
     * @param sides The number of sides of the circle.
     */
    Circle(Vec3D<GLfloat> position, GLfloat radius, GLint sides) : Shape(position)
    {
        this->radius = radius;
        this->set_sides(sides);
    }

    /**
     * @brief Checks if a point is inside of the circle.
     *
     * @param point The point
     */
    bool contains(Vec2D<GLfloat> point) override
    {
        Vec3D<GLfloat> center = this->get_position();
        Vec2D<GLfloat> offset = point - Vec2D<GLfloat>(center.x, center.y);

        return offset.magnitude() <= this->radius;
    }

    /**
     * @brief Gets the number of sides of the circle.
     *
     * @return The number of sides of the circle.
     */
    GLint get_sides()
    {
        return this->sides;
    }

    /**
     * @brief Gets the radius of the circle.
     *
     * @return The radius of the circle.
     */
    GLfloat get_radius()
    {
        return this->radius;
    }

    /**
     * @brief Gets the number of vertices of the circle, without the outline. The first one is
     * the center.
     *
     * @return The number of vertices of the circle.
     */
    GLint get_num_of_vertices()
    {
        return this->sides + EXTRA_VERTICES;
    }

    /**
     * @brief Sets the number of sides of the circle.
     *
     * @param sides The number of sides to set the circle to.
     */
    void set_sides(GLint sides)
    {
        this->sides = std::max(sides, MIN_SIDES);
        this->set_outdated();
    }

    /**
     * @brief Sets the radius of the circle.
     *
     * @param radius The radius to set the circle to.
     */
    void set_radius(GLfloat radius)
    {
        this->radius = radius;
        this->set_outdated();
    }
};

#endif // SHAPES_CIRCLE_HPP
