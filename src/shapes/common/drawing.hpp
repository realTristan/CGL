#ifndef SHAPES_DRAWING_HPP
#define SHAPES_DRAWING_HPP

#include <GLFW/glfw3.h>

#include <utils/color.hpp>

// The OpenGL calls that every shape needs
class Drawing
{
public:
    // The x, y and z
    static constexpr int NUMBERS_PER_VERTEX = 3;

    /**
     * @brief Sets the color that is used from now on.
     *
     * @param color The color
     */
    static void set_color(Color color)
    {
        glColor4ub(color.r, color.g, color.b, color.a);
    }

    /**
     * @brief Starts using an array of vertices. Call end_vertices when done.
     *
     * @param vertices The x, y and z of each vertex
     */
    static void begin_vertices(const GLfloat *vertices)
    {
        glEnableClientState(GL_VERTEX_ARRAY);
        glVertexPointer(NUMBERS_PER_VERTEX, GL_FLOAT, 0, vertices);
    }

    /**
     * @brief Stops using the array of vertices.
     */
    static void end_vertices()
    {
        glDisableClientState(GL_VERTEX_ARRAY);
    }
};

#endif // SHAPES_DRAWING_HPP
