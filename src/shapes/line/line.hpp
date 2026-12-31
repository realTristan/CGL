#ifndef SHAPES_LINE_HPP
#define SHAPES_LINE_HPP

#include <GLFW/glfw3.h>

#include <shapes/common/drawing.hpp>

#include <utils/vector3d.hpp>
#include <utils/color.hpp>
#include <utils/math.h>

#include <math.h>
#include <algorithm>
#include <vector>

class Line
{
private:
    static constexpr GLint CORNERS = 4;

    Vec3D<GLfloat> start_position;
    Vec3D<GLfloat> end_position;

    Color color = WHITE;
    GLfloat width = 1;

    // The vertices are only created again after something has changed
    std::vector<GLfloat> vertices;
    bool is_outdated = true;

    static void add_vertex(std::vector<GLfloat> *vertices, Vec3D<GLfloat> vertex)
    {
        vertices->push_back(vertex.x);
        vertices->push_back(vertex.y);
        vertices->push_back(vertex.z);
    }

    /**
     * @brief Creates the vertices that the line is drawn with. These are the four corners,
     * since the lines of OpenGL are thinner on high DPI screens and can't always be thick.
     */
    std::vector<GLfloat> create_vertices()
    {
        // Thicken steep lines sideways and flat lines upwards
        Vec3D<GLfloat> size = this->end_position - this->start_position;
        bool is_steep = fabs(size.y) > fabs(size.x);

        // Anything thinner than a pixel would have gaps in it
        GLfloat width = ceil(this->width);

        // A line at an angle has to move further to be just as thick
        GLfloat longest_side = std::max(fabs(size.x), fabs(size.y));

        if (longest_side > 0)
        {
            width *= hypot(size.x, size.y) / longest_side;
        }

        Vec3D<GLfloat> offset = is_steep ? Vec3D<GLfloat>(width, 0, 0) : Vec3D<GLfloat>(0, width, 0);

        std::vector<GLfloat> vertices;
        Line::add_vertex(&vertices, this->start_position);
        Line::add_vertex(&vertices, this->end_position);
        Line::add_vertex(&vertices, this->end_position + offset);
        Line::add_vertex(&vertices, this->start_position + offset);

        return vertices;
    }

    void update_vertices()
    {
        if (this->is_outdated)
        {
            this->vertices = this->create_vertices();
            this->is_outdated = false;
        }
    }

protected:
    /**
     * @brief Sets the end position of the line.
     *
     * @param end_position The end position of the line.
     */
    void set_end_position(Vec3D<GLfloat> end_position)
    {
        this->end_position = end_position;
        this->is_outdated = true;
    }

public:
    /**
     * @brief Creates a new line.
     *
     * @param start_position The start position of the line.
     * @param width The width of the line.
     * @param color The color of the line.
     */
    Line(Vec3D<GLfloat> start_position, GLfloat width = 1, Color color = WHITE)
    {
        this->start_position = start_position;
        this->end_position = start_position;
        this->color = color;
        this->width = width;
    }

    virtual ~Line() = default;

    /**
     * @brief Gets the start position of the line.
     *
     * @return The start position of the line.
     */
    Vec3D<GLfloat> get_start_position()
    {
        return this->start_position;
    }

    /**
     * @brief Gets the color of the line.
     *
     * @return The color of the line.
     */
    Color get_color()
    {
        return this->color;
    }

    /**
     * @brief Gets the width of the line.
     *
     * @return The width of the line.
     */
    GLfloat get_width()
    {
        return this->width;
    }

    /**
     * @brief Sets the color of the line.
     *
     * @param color The color of the line.
     */
    void set_color(Color color)
    {
        this->color = color;
    }

    /**
     * @brief Sets the width of the line.
     *
     * @param width The width of the line.
     */
    void set_width(GLfloat width)
    {
        this->width = width;
        this->is_outdated = true;
    }

    /**
     * @brief Sets the start position of the line.
     *
     * @param start_position The start position of the line.
     */
    virtual void set_start_position(Vec3D<GLfloat> start_position)
    {
        this->start_position = start_position;
        this->is_outdated = true;
    }

    /**
     * @brief Gets the end position of the line.
     *
     * @return The end position of the line.
     */
    Vec3D<GLfloat> get_end_position()
    {
        return this->end_position;
    }

    /**
     * @brief Gets the vertices that the line is drawn with. These are its four corners.
     *
     * @return The x, y and z of each vertex.
     */
    std::vector<GLfloat> get_vertices()
    {
        this->update_vertices();

        return this->vertices;
    }

    /**
     * @brief Draws the line.
     */
    void draw()
    {
        this->update_vertices();

        Drawing::begin_vertices(this->vertices.data());
        Drawing::set_color(this->color);
        glDrawArrays(GL_TRIANGLE_FAN, 0, CORNERS);
        Drawing::end_vertices();
    }
};

#endif // SHAPES_LINE_HPP
