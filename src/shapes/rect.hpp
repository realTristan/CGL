#ifndef SHAPES_RECT_HPP
#define SHAPES_RECT_HPP

#include <GLFW/glfw3.h>

#include <shapes/common/shape.hpp>
#include <shapes/common/vertices3d.hpp>

#include <utils/vector2d.hpp>
#include <utils/vector3d.hpp>

#include <algorithm>

/**
 * @brief A class that represents a rectangle. Its position is the bottom left corner.
 */
class Rect : public Shape
{
private:
    static constexpr GLint CORNERS = 4;

    // The outline is a strip that goes back to the first corner. Every corner has a vertex
    // on the outside and one on the inside
    static constexpr GLint OUTLINE_VERTICES = (CORNERS + 1) * 2;

    GLfloat width;
    GLfloat height;

    /**
     * @brief Gets a corner of the rectangle, counterclockwise from the bottom left.
     *
     * @param index The index of the corner
     * @param margin How far it is from the edges
     */
    Vertex3D get_corner(int index, GLfloat margin)
    {
        int corner = index % CORNERS;
        bool is_right = corner == 1 || corner == 2;
        bool is_top = corner == 2 || corner == 3;

        Vec3D<GLfloat> position = this->get_position();
        GLfloat x = is_right ? this->width - margin : margin;
        GLfloat y = is_top ? this->height - margin : margin;

        return Vertex3D(position.x + x, position.y + y, position.z);
    }

    /**
     * @brief Gets the outline width that fits inside of the rectangle.
     */
    GLfloat get_safe_outline_width()
    {
        return std::min({this->get_outline_width(), this->width / 2, this->height / 2});
    }

protected:
    Vertices3D create_vertices() override
    {
        Vertices3D vertices;
        GLfloat outline_width = this->get_safe_outline_width();

        for (int i = 0; i < CORNERS; i++)
        {
            vertices.push_back(this->get_corner(i, 0));
        }

        for (int i = 0; i <= CORNERS; i++)
        {
            vertices.push_back(this->get_corner(i, 0));
            vertices.push_back(this->get_corner(i, outline_width));
        }

        return vertices;
    }

    void draw_fill() override
    {
        glDrawArrays(GL_TRIANGLE_FAN, 0, CORNERS);
    }

    void draw_outline() override
    {
        // This isn't made of lines, since thick ones leave a gap in the corners
        glDrawArrays(GL_TRIANGLE_STRIP, CORNERS, OUTLINE_VERTICES);
    }

public:
    /**
     * @brief Creates a new rectangle. The outline is on the inside of it.
     *
     * @param position The position of the bottom left corner.
     * @param width The width of the rectangle.
     * @param height The height of the rectangle.
     */
    Rect(Vec3D<GLfloat> position, GLfloat width, GLfloat height) : Shape(position)
    {
        this->set_size(width, height);
    }

    /**
     * @brief Checks if a point is inside of the rectangle.
     *
     * @param point The point
     */
    bool contains(Vec2D<GLfloat> point) override
    {
        Vec2D<GLfloat> closest = this->get_closest_point(point);

        return closest.x == point.x && closest.y == point.y;
    }

    /**
     * @brief Gets the point inside of the rectangle that is the closest to another one.
     *
     * @param point The other point
     */
    Vec2D<GLfloat> get_closest_point(Vec2D<GLfloat> point)
    {
        Vec3D<GLfloat> position = this->get_position();
        GLfloat x = std::clamp(point.x, position.x, position.x + this->width);
        GLfloat y = std::clamp(point.y, position.y, position.y + this->height);

        return Vec2D<GLfloat>(x, y);
    }

    /**
     * @brief Gets the width of the rectangle.
     *
     * @return The width of the rectangle.
     */
    GLfloat get_width()
    {
        return this->width;
    }

    /**
     * @brief Gets the height of the rectangle.
     *
     * @return The height of the rectangle.
     */
    GLfloat get_height()
    {
        return this->height;
    }

    /**
     * @brief Sets the size of the rectangle. It can't be negative.
     *
     * @param width The width of the rectangle.
     * @param height The height of the rectangle.
     */
    void set_size(GLfloat width, GLfloat height)
    {
        this->width = std::max(width, 0.0f);
        this->height = std::max(height, 0.0f);
        this->set_outdated();
    }
};

#endif // SHAPES_RECT_HPP
