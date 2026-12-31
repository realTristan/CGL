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

static bool near(const Vec3D<GLfloat> &a, const Vec3D<GLfloat> &b)
{
    return near(a.x, b.x) && near(a.y, b.y) && near(a.z, b.z);
}

// Read a vertex from an array of numbers
static Vec3D<GLfloat> get_vertex(const GLfloat *vertices, int index)
{
    const GLfloat *vertex = vertices + index * 3;

    return Vec3D<GLfloat>(vertex[0], vertex[1], vertex[2]);
}

static void test_circle_vertices()
{
    const Vec3D<GLfloat> CENTER = Vec3D<GLfloat>(100, 50, 0);
    const GLfloat RADIUS = 10;

    Circle circle(CENTER, RADIUS, 4);
    const GLfloat *vertices = circle.get_vertices();
    CHECK(circle.get_num_of_vertices() == 6);
    CHECK(near(get_vertex(vertices, 0), CENTER));

    for (int i = 1; i < circle.get_num_of_vertices(); i++)
    {
        Vec3D<GLfloat> offset = get_vertex(vertices, i) - CENTER;
        CHECK(near(offset.magnitude(), RADIUS));
    }

    // The outside is closed, and goes all the way around
    CHECK(near(get_vertex(vertices, 1), get_vertex(vertices, 5)));
    CHECK(near(get_vertex(vertices, 1), Vec3D<GLfloat>(100, 60, 0)));
    CHECK(near(get_vertex(vertices, 3), Vec3D<GLfloat>(100, 40, 0)));
}

static void test_circle_sides()
{
    // A circle needs at least 3 sides
    Circle circle(Vec3D<GLfloat>(100, 50, 0), 10, 4);
    circle.set_sides(0);
    CHECK(circle.get_sides() == 3);
    CHECK(circle.get_num_of_vertices() == 5);
}

static void test_angled_line()
{
    // A line is as long as its length, at its angle
    AngledLine line(Vec3D<GLfloat>(10, 20, 0), 100, 60);
    CHECK(near(line.get_angle(), 60));
    CHECK(near(line.get_end_position(), Vec3D<GLfloat>(60, 106.6025, 0)));

    // The end follows the angle and the start
    line.set_angle(90);
    CHECK(near(line.get_angle(), 90));
    CHECK(near(line.get_end_position(), Vec3D<GLfloat>(10, 120, 0)));

    line.set_start_position(Vec3D<GLfloat>(0, 0, 0));
    CHECK(near(line.get_end_position(), Vec3D<GLfloat>(0, 100, 0)));
}

static void test_line_vertices()
{
    // Every vertex belongs to the line, even if the width isn't a whole number. A
    // vertical line gets thicker sideways
    PositionedLine line(Vec3D<GLfloat>(50, 50, 0), Vec3D<GLfloat>(50, 90, 0), 2.5);
    std::vector<GLfloat> vertices = line.get_vertices();
    const int THIN_LINES = 3;
    CHECK(vertices.size() == THIN_LINES * 2 * 3);

    for (int i = 0; i < THIN_LINES; i++)
    {
        CHECK(near(get_vertex(vertices.data(), i * 2), Vec3D<GLfloat>(50 + i, 50, 0)));
        CHECK(near(get_vertex(vertices.data(), i * 2 + 1), Vec3D<GLfloat>(50 + i, 90, 0)));
    }
}

static bool is_close(int a, int b)
{
    return abs(a - b) <= 1;
}

// Check the color of a pixel, from the bottom left
static bool pixel_is(int x, int y, Color color)
{
    GLubyte pixel[4] = {};
    glReadPixels(x, y, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, pixel);

    return is_close(pixel[0], color.r) && is_close(pixel[1], color.g) && is_close(pixel[2], color.b);
}

static void test_clear(Window *window)
{
    // Colors go from 0 to 255
    window->clear(ORANGE);
    CHECK(pixel_is(100, 100, ORANGE));
}

static void test_drawing_circle(Window *window)
{
    Circle circle(Vec3D<GLfloat>(100, 100, 0), 50, 64);
    circle.set_fill_color(PINK);
    circle.set_outline_color(BLUE);
    circle.set_outline_width(3);

    window->clear(BLACK);
    circle.draw();

    // The outline doesn't go through the center of the circle
    CHECK(pixel_is(100, 100, PINK));
    CHECK(pixel_is(125, 100, PINK));
    CHECK(pixel_is(75, 100, PINK));

    CHECK(pixel_is(150, 100, BLUE));
    CHECK(pixel_is(100, 50, BLUE));
    CHECK(pixel_is(160, 100, BLACK));
}

static void test_drawing_line(Window *window)
{
    PositionedLine line(Vec3D<GLfloat>(50.5, 20, 0), Vec3D<GLfloat>(50.5, 180, 0), 5);
    window->clear(BLACK);
    line.draw();

    CHECK(pixel_is(49, 100, BLACK));
    CHECK(pixel_is(50, 100, WHITE));
    CHECK(pixel_is(54, 100, WHITE));
    CHECK(pixel_is(55, 100, BLACK));
}

static void test_keys(Window *window)
{
    // Nothing is pressed
    GLFWwindow *glfw_window = window->get_glfw_window();

    for (int key : {Keys::MOUSE_BUTTON_LEFT, Keys::MOUSE_BUTTON_MIDDLE, Keys::SPACE, Keys::A, Keys::UNKNOWN})
    {
        CHECK(!Keys::pressed(glfw_window, key));
        CHECK(!Keys::down(glfw_window, key));
        CHECK(Keys::released(glfw_window, key));
    }

    CHECK(glfwGetError(NULL) == GLFW_NO_ERROR);
}

static void test_framerate(Window *window)
{
    // The framerate is in frames per second, and not in screen refreshes
    window->set_framerate(50);
    double start = glfwGetTime();

    for (int i = 0; i < 25; i++)
    {
        window->display();
    }

    double time = glfwGetTime() - start;
    CHECK(time > 0.4);
    CHECK(time < 1.0);
}

static void test_second_window(Window *window)
{
    // Closing a window doesn't close the other ones
    Window second(100, 100, "Second");
    CHECK(second.init());
    second.close();
    second.close();
    CHECK(window->is_open());

    std::unique_ptr<Vec2D<double>> mouse(window->get_mouse_position());
    CHECK(glfwGetError(NULL) == GLFW_NO_ERROR);
}

static void test_window()
{
    if (!glfwInit())
    {
        std::cout << "There is no screen, skipping the drawing tests" << std::endl;

        return;
    }

    glfwWindowHint(GLFW_VISIBLE, GLFW_FALSE);
    Window window(200, 200, "Test");

    if (!window.init())
    {
        std::cout << "A window can't be opened, skipping the drawing tests" << std::endl;

        return;
    }

    test_clear(&window);
    test_drawing_circle(&window);
    test_drawing_line(&window);
    test_keys(&window);
    test_framerate(&window);
    test_second_window(&window);

    window.close();
}

int main()
{
    test_math();

    test_circle_vertices();
    test_circle_sides();
    test_angled_line();
    test_line_vertices();

    test_window();

    bool passed = failures == 0;
    std::cout << (passed ? "All tests passed" : "Some tests failed") << std::endl;

    return passed ? 0 : 1;
}
