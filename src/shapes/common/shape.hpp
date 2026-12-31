#ifndef SHAPES_SHAPE_HPP
#define SHAPES_SHAPE_HPP

#include <GLFW/glfw3.h>

#include <shapes/common/drawing.hpp>
#include <shapes/common/vertices3d.hpp>

#include <utils/vector2d.hpp>
#include <utils/vector3d.hpp>
#include <utils/color.hpp>

/**
 * @brief Everything that the shapes with an inside and an outline share.
 */
class Shape
{
private:
    Vertices3D vertices;

    // The vertices are only created again after something has changed
    bool is_outdated = true;

    Vec3D<GLfloat> position;
    Color fill_color = WHITE;
    Color outline_color = WHITE;
    GLfloat outline_width = 0;
    bool filled = true;

protected:
    /**
     * @brief Creates the vertices of the shape. It's called when they are needed.
     */
    virtual Vertices3D create_vertices() = 0;

    /**
     * @brief Draws the inside. The color and the vertices are already set.
     */
    virtual void draw_fill() = 0;

    /**
     * @brief Draws the outline. The color and the vertices are already set.
     */
    virtual void draw_outline() = 0;

    /**
     * @brief Creates the vertices again before the shape is drawn the next time.
     */
    void set_outdated()
    {
        this->is_outdated = true;
    }

public:
    Shape(Vec3D<GLfloat> position)
    {
        this->position = position;
    }

    virtual ~Shape() = default;

    /**
     * @brief Checks if a point is inside of the shape, e.g. window->get_mouse().
     *
     * @param point The point
     */
    virtual bool contains(Vec2D<GLfloat> point) = 0;

    /**
     * @brief Gets the position of the shape.
     *
     * @return The position of the shape.
     */
    Vec3D<GLfloat> get_position()
    {
        return this->position;
    }

    /**
     * @brief Gets the fill color of the shape.
     *
     * @return The fill color of the shape.
     */
    Color get_fill_color()
    {
        return this->fill_color;
    }

    /**
     * @brief Gets the outline color of the shape.
     *
     * @return The outline color of the shape.
     */
    Color get_outline_color()
    {
        return this->outline_color;
    }

    /**
     * @brief Gets the outline width of the shape.
     *
     * @return The outline width of the shape.
     */
    GLfloat get_outline_width()
    {
        return this->outline_width;
    }

    /**
     * @brief Checks if the inside of the shape is drawn.
     */
    bool is_filled()
    {
        return this->filled;
    }

    /**
     * @brief Gets the vertices of the shape.
     *
     * @return The x, y and z of each vertex. They are valid until the shape changes.
     */
    const GLfloat *get_vertices()
    {
        if (this->is_outdated)
        {
            this->update_vertices();
        }

        // A Vec3D is just three numbers, so an array of them is an array of numbers too
        return &this->vertices.as_vec3d_arr()->x;
    }

    /**
     * @brief Sets the position of the shape.
     *
     * @param position The position to set the shape to.
     */
    void set_position(Vec3D<GLfloat> position)
    {
        this->position = position;
        this->set_outdated();
    }

    /**
     * @brief Sets the fill color of the shape.
     *
     * @param color The color to set the fill color to.
     */
    void set_fill_color(Color color)
    {
        this->fill_color = color;
    }

    /**
     * @brief Sets the outline color of the shape.
     *
     * @param color The color to set the outline color to.
     */
    void set_outline_color(Color color)
    {
        this->outline_color = color;
    }

    /**
     * @brief Sets the outline width of the shape.
     *
     * @param width The width to set the outline width to.
     */
    void set_outline_width(GLfloat width)
    {
        this->outline_width = width;
        this->set_outdated();
    }

    /**
     * @brief Sets if the inside of the shape is drawn. If it isn't, then only the outline is.
     *
     * @param filled True to draw the inside.
     */
    void set_filled(bool filled)
    {
        this->filled = filled;
    }

    /**
     * @brief Updates the vertices of the shape.
     */
    void update_vertices()
    {
        this->vertices = this->create_vertices();
        this->is_outdated = false;
    }

    /**
     * @brief Draws the shape.
     */
    void draw()
    {
        Drawing::begin_vertices(this->get_vertices());

        if (this->filled)
        {
            Drawing::set_color(this->fill_color);
            this->draw_fill();
        }

        if (this->outline_width > 0)
        {
            Drawing::set_color(this->outline_color);
            this->draw_outline();
        }

        Drawing::end_vertices();
    }
};

#endif // SHAPES_SHAPE_HPP
