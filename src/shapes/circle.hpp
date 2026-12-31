#ifndef SHAPES_CIRCLE_HPP
#define SHAPES_CIRCLE_HPP

#include <GLFW/glfw3.h>

#include <shapes/common/drawing.hpp>
#include <shapes/common/vertices3d.hpp>

#include <utils/vector3d.hpp>
#include <utils/color.hpp>
#include <utils/math.h>

#include <math.h>
#include <algorithm>

/**
 * @brief A class that represents a circle.
 *
 */
class Circle
{
private:
    static constexpr GLint MIN_SIDES = 3;

    // The center, and the first side again so that the circle is closed
    static constexpr GLint EXTRA_VERTICES = 2;

    GLint sides;
    GLint num_of_vertices;
    Vertices3D vertices;

    Vec3D<GLfloat> position;
    GLfloat radius;

    Color fill_color = WHITE;
    Color outline_color = WHITE;
    GLfloat outline_width = 0;

    /**
     * @brief Gets one of the vertices that are on the outside of the circle.
     *
     * @param side The side that it belongs to
     */
    Vertex3D get_side_vertex(int side)
    {
        double angle = side * 2 * M_PI / this->sides;
        GLfloat x = this->position.x + this->radius * cos(angle);
        GLfloat y = this->position.y + this->radius * sin(angle);

        return Vertex3D(x, y, this->position.z);
    }

    void draw_fill()
    {
        Drawing::set_color(this->fill_color);
        glDrawArrays(GL_TRIANGLE_FAN, 0, this->num_of_vertices);
    }

    void draw_outline()
    {
        // Skip the first vertex, so that it doesn't go through the center
        Drawing::set_color(this->outline_color);
        glLineWidth(this->outline_width);
        glDrawArrays(GL_LINE_LOOP, 1, this->sides);
    }

public:
    /**
     * @brief Creates a new circle.
     *
     * @param position The position of the circle.
     * @param radius The radius of the circle.
     * @param sides The number of sides of the circle.
     */
    Circle(Vec3D<GLfloat> position, GLfloat radius, GLint sides)
    {
        this->position = position;
        this->radius = radius;
        this->set_sides(sides);
    }

    /**
     * @brief Gets the fill color of the circle.
     *
     * @return The fill color of the circle.
     */
    Color get_fill_color()
    {
        return this->fill_color;
    }

    /**
     * @brief Gets the outline color of the circle.
     *
     * @return The outline color of the circle.
     */
    Color get_outline_color()
    {
        return this->outline_color;
    }

    /**
     * @brief Gets the outline width of the circle.
     *
     * @return The outline width of the circle.
     */
    GLfloat get_outline_width()
    {
        return this->outline_width;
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
     * @brief Gets the position of the circle.
     *
     * @return The position of the circle.
     */
    Vec3D<GLfloat> get_position()
    {
        return this->position;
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
     * @brief Gets the vertices of the circle. The first one is the center.
     *
     * @return The x, y and z of each vertex. They are valid until the circle changes.
     */
    const GLfloat *get_vertices()
    {
        // A Vec3D is just three numbers, so an array of them is an array of numbers too
        return &this->vertices.as_vec3d_arr()->x;
    }

    /**
     * @brief Gets the number of vertices of the circle.
     *
     * @return The number of vertices of the circle.
     */
    GLint get_num_of_vertices()
    {
        return this->num_of_vertices;
    }

    /**
     * @brief Sets the fill color of the circle.
     *
     * @param color The color to set the fill color to.
     */
    void set_fill_color(Color color)
    {
        this->fill_color = color;
    }

    /**
     * @brief Sets the outline color of the circle.
     *
     * @param color The color to set the outline color to.
     */
    void set_outline_color(Color color)
    {
        this->outline_color = color;
    }

    /**
     * @brief Sets the outline width of the circle.
     *
     * @param width The width to set the outline width to.
     */
    void set_outline_width(GLfloat width)
    {
        this->outline_width = width;
    }

    /**
     * @brief Sets the number of sides of the circle.
     *
     * @param sides The number of sides to set the circle to.
     */
    void set_sides(GLint sides)
    {
        this->sides = std::max(sides, MIN_SIDES);
        this->num_of_vertices = this->sides + EXTRA_VERTICES;
        this->update_vertices();
    }

    /**
     * @brief Sets the position of the circle.
     *
     * @param position The position to set the circle to.
     */
    void set_position(Vec3D<GLfloat> position)
    {
        this->position = position;
        this->update_vertices();
    }

    /**
     * @brief Sets the radius of the circle.
     *
     * @param radius The radius to set the circle to.
     */
    void set_radius(GLfloat radius)
    {
        this->radius = radius;
        this->update_vertices();
    }

    /**
     * @brief Updates the vertices of the circle.
     */
    void update_vertices()
    {
        // The first vertex is the center
        this->vertices = Vertices3D(this->num_of_vertices, this->position);

        for (int i = 1; i < this->num_of_vertices; i++)
        {
            this->vertices.set(i, this->get_side_vertex(i));
        }
    }

    /**
     * @brief Draws the circle.
     */
    void draw()
    {
        Drawing::begin_vertices(this->get_vertices());
        this->draw_fill();

        if (this->outline_width > 0)
        {
            this->draw_outline();
        }

        Drawing::end_vertices();
    }
};

#endif // SHAPES_CIRCLE_HPP
