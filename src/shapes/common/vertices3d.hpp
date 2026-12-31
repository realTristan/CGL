#ifndef SHAPES_VERTICES3D_HPP
#define SHAPES_VERTICES3D_HPP

#include <GLFW/glfw3.h>

#include <shapes/common/drawing.hpp>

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

    Vertices3D(int n)
    {
        this->points = std::vector<Vertex3D>(n);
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
     * @brief Push a vertex into the vertices at the front
     *
     * @param v The vertex to push front
     */
    void push_front(Vertex3D v)
    {
        this->points.insert(this->points.begin(), v);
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
     * @brief Get the vertices in a vector of Vec3D<GLfloat>
     *
     * @return The vertices in a vector array
     */
    std::vector<Vertex3D> as_vector()
    {
        return this->points;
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

    /**
     * @brief Returns the vertices as a GLfloat array.
     *
     * @return GLfloat* The vertices as a GLfloat array.
     */
    GLfloat *as_glfloat_arr()
    {
        // The caller has to delete[] this
        GLfloat *vertices = new GLfloat[this->points.size() * Drawing::NUMBERS_PER_VERTEX];
        size_t i = 0;

        for (const Vertex3D &point : this->points)
        {
            vertices[i++] = point.x;
            vertices[i++] = point.y;
            vertices[i++] = point.z;
        }

        return vertices;
    }
};

#endif // SHAPES_VERTICES3D_HPP
