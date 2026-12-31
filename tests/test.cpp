// The tests. The ones that draw need a screen, they are skipped if there isn't one

#include <shapes/circle.hpp>
#include <shapes/line/angled.hpp>
#include <shapes/line/positioned.hpp>
#include <utils/color.hpp>
#include <utils/math.h>
#include <utils/vector2d.hpp>
#include <utils/vector3d.hpp>
#include <window/keys.hpp>
#include <window/window.hpp>

#include <iostream>
#include <memory>

static int failures = 0;

#define CHECK(condition)                                                                                     \
    if (!(condition))                                                                                        \
    {                                                                                                        \
        failures++;                                                                                          \
        std::cerr << "FAILED " << __FILE__ << ":" << __LINE__ << ": " #condition "\n";                       \
    }

static bool near(double a, double b, double tolerance = 0.001)
{
    return fabs(a - b) <= tolerance;
}

static void test_math()
{
    CHECK(near(Vec2D<float>(3, 4).magnitude(), 5));
    CHECK(near(Vec3D<float>(2, 3, 6).magnitude(), 7));
    CHECK(near(M_PI_2, M_PI / 2));
}

static void test_circle()
{
    Circle circle(Vec3D<GLfloat>(100, 50, 0), 10, 4);
    const GLfloat *vertices = circle.get_vertices();
    CHECK(circle.get_num_of_vertices() == 6);
    CHECK(near(vertices[0], 100) && near(vertices[1], 50));

    for (int i = 1; i < 6; i++)
    {
        CHECK(near(hypot(vertices[i * 3] - 100, vertices[i * 3 + 1] - 50), 10));
    }

    // The outside is closed, and goes all the way around
    CHECK(near(vertices[3], vertices[15]) && near(vertices[4], vertices[16]));
    CHECK(near(vertices[3], 100) && near(vertices[4], 60));
    CHECK(near(vertices[9], 100) && near(vertices[10], 40));

    // A circle needs at least 3 sides
    circle.set_sides(0);
    CHECK(circle.get_sides() == 3 && circle.get_num_of_vertices() == 5);
}

static void test_lines()
{
    // A line is as long as its length, at its angle
    AngledLine line(Vec3D<GLfloat>(10, 20, 0), 100, 60);
    CHECK(near(line.get_angle(), 60));
    CHECK(near(line.get_end_position().x, 60) && near(line.get_end_position().y, 106.602));

    // The end follows the angle and the start
    line.set_angle(90);
    CHECK(near(line.get_angle(), 90));
    CHECK(near(line.get_end_position().x, 10) && near(line.get_end_position().y, 120));
    line.set_start_position(Vec3D<GLfloat>(0, 0, 0));
    CHECK(near(line.get_end_position().x, 0) && near(line.get_end_position().y, 100));

    // Every vertex belongs to the line, even if the width isn't a whole number. A
    // vertical line gets thicker sideways
    PositionedLine vertical(Vec3D<GLfloat>(50, 50, 0), Vec3D<GLfloat>(50, 90, 0), 2.5);
    std::vector<GLfloat> vertices = vertical.get_vertices();
    CHECK(vertices.size() == 3 * 2 * 3);

    for (size_t i = 0; i < vertices.size(); i += 6)
    {
        CHECK(near(vertices[i], 50 + i / 6) && near(vertices[i + 3], 50 + i / 6));
        CHECK(near(vertices[i + 1], 50) && near(vertices[i + 4], 90));
    }
}

// Check the color of a pixel, from the bottom left
static bool pixel_is(int x, int y, Color color)
{
    GLubyte pixel[4];
    glReadPixels(x, y, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, pixel);

    return abs(pixel[0] - color.r) <= 1 && abs(pixel[1] - color.g) <= 1 && abs(pixel[2] - color.b) <= 1;
}

static void test_drawing()
{
    if (!glfwInit())
    {
        std::cout << "There is no screen, skipping the drawing tests" << std::endl;

        return;
    }

    glfwWindowHint(GLFW_VISIBLE, GLFW_FALSE);
    Window window(200, 200, "Test"), second(100, 100, "Second");

    if (!window.init())
    {
        std::cout << "A window can't be opened, skipping the drawing tests" << std::endl;

        return;
    }

    // Colors go from 0 to 255
    window.clear(ORANGE);
    CHECK(pixel_is(100, 100, ORANGE));

    // The outline doesn't go through the center of the circle
    Circle circle(Vec3D<GLfloat>(100, 100, 0), 50, 64);
    circle.set_fill_color(PINK);
    circle.set_outline_color(BLUE);
    circle.set_outline_width(3);
    window.clear(BLACK);
    circle.draw();
    CHECK(pixel_is(100, 100, PINK) && pixel_is(125, 100, PINK) && pixel_is(75, 100, PINK));
    CHECK(pixel_is(150, 100, BLUE) && pixel_is(100, 50, BLUE));
    CHECK(pixel_is(160, 100, BLACK));

    PositionedLine line(Vec3D<GLfloat>(50.5, 20, 0), Vec3D<GLfloat>(50.5, 180, 0), 5);
    window.clear(BLACK);
    line.draw();
    CHECK(pixel_is(50, 100, WHITE) && pixel_is(54, 100, WHITE));
    CHECK(pixel_is(49, 100, BLACK) && pixel_is(55, 100, BLACK));

    // Nothing is pressed
    for (int key : {Keys::MOUSE_BUTTON_LEFT, Keys::MOUSE_BUTTON_MIDDLE, Keys::SPACE, Keys::A, -1})
    {
        CHECK(!Keys::pressed(window.get_glfw_window(), key));
        CHECK(!Keys::down(window.get_glfw_window(), key));
        CHECK(Keys::released(window.get_glfw_window(), key));
    }

    CHECK(glfwGetError(NULL) == GLFW_NO_ERROR);

    // The framerate is in frames per second, and not in screen refreshes
    window.set_framerate(50);
    double start = glfwGetTime();

    for (int i = 0; i < 25; i++)
    {
        window.display();
    }

    double time = glfwGetTime() - start;
    CHECK(time > 0.4 && time < 1.0);

    // Closing a window doesn't close the other ones
    CHECK(second.init());
    second.close();
    second.close();
    CHECK(window.is_open());
    std::unique_ptr<Vec2D<double>> mouse(window.get_mouse_position());
    CHECK(glfwGetError(NULL) == GLFW_NO_ERROR);
    window.close();
}

int main()
{
    test_math();
    test_circle();
    test_lines();
    test_drawing();

    std::cout << (failures == 0 ? "All tests passed" : "Some tests failed") << std::endl;

    return failures == 0 ? 0 : 1;
}
