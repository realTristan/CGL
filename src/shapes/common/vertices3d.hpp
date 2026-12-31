#ifndef SHAPES_VERTICES3D_HPP
#define SHAPES_VERTICES3D_HPP

#include <GLFW/glfw3.h>

#include <utils/vector3d.hpp>

#include <vector>

typedef Vec3D<GLfloat> Vertex3D;

class Vertices3D
{
private:
    std::vector<Vertex3D> points;

public:
    Vertices3D()
    {
        this->points = std::vector<Vertex3D>();
    }

    Vertices3D(int n, Vertex3D v)
    {
        this->points = std::vector<Vertex3D>(n, v);
    }

    /**
     * @brief Pushback a vertex into the vertices
     *
     * @param v The vertex to push back
     */
    void push_back(Vertex3D v)
    {
        this->points.push_back(v);
    }

    /**
     * @brief Sets the vertex at the specified index.
     *
     * @param i The index of the vertex to set.
     * @param v The vertex to set.
     */
    void set(int i, Vertex3D v)
    {
        if (i >= 0 && i < (int)this->points.size())
        {
            this->points[i] = v;
        }
    }

    /**
     * @brief Get the vertices in an array of Vec3D<GLfloat>
     *
     * @return The vertices in an array
     */
    Vec3D<GLfloat> *as_vec3d_arr()
    {
        return this->points.data();
    }
};

#endif // SHAPES_VERTICES3D_HPP
