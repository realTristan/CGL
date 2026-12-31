// The tests. The ones that draw need a screen, they are skipped if there isn't one

#include <shapes/circle.hpp>
#include <shapes/rect.hpp>
#include <shapes/line/angled.hpp>
#include <shapes/line/positioned.hpp>
#include <testing/breakout.hpp>
#include <utils/color.hpp>
#include <utils/math.h>
#include <utils/vector2d.hpp>
#include <utils/vector3d.hpp>
#include <window/input.hpp>
#include <window/keys.hpp>
#include <window/window.hpp>

#include <iostream>
#include <string>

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

static void test_chaining()
{
    Vec2D<float> a(1, 2);
    a.set(2, 3).multiply(Vec2D<float>(6, 4)).divide(Vec2D<float>(2, 3)).add(3).subtract(1);
    CHECK(near(a.x, 8) && near(a.y, 6));

    Vec3D<float> b(1, 2, 3);
    b.set(2, 3, 4).multiply(Vec3D<float>(6, 4, 2)).divide(Vec3D<float>(2, 3, 4)).add(3).subtract(1);
    CHECK(near(b.x, 8) && near(b.y, 6) && near(b.z, 4));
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

    // Also when it's used as any other line
    Line &base = line;
    base.set_start_position(Vec3D<GLfloat>(50, 50, 0));
    CHECK(near(line.get_end_position(), Vec3D<GLfloat>(50, 150, 0)));
}

static void test_line_vertices()
{
    // A vertical line gets thicker sideways, by a whole number of pixels
    PositionedLine line(Vec3D<GLfloat>(50, 50, 0), Vec3D<GLfloat>(50, 90, 0), 2.5);
    std::vector<GLfloat> vertices = line.get_vertices();
    CHECK(vertices.size() == 4 * 3);
    CHECK(near(get_vertex(vertices.data(), 0), Vec3D<GLfloat>(50, 50, 0)));
    CHECK(near(get_vertex(vertices.data(), 1), Vec3D<GLfloat>(50, 90, 0)));
    CHECK(near(get_vertex(vertices.data(), 2), Vec3D<GLfloat>(53, 90, 0)));
    CHECK(near(get_vertex(vertices.data(), 3), Vec3D<GLfloat>(53, 50, 0)));

    // A diagonal line is just as thick, so its corners are further apart. The depth doesn't matter
    PositionedLine diagonal(Vec3D<GLfloat>(0, 0, 0), Vec3D<GLfloat>(40, 40, -20), 10);
    CHECK(near(get_vertex(diagonal.get_vertices().data(), 3), Vec3D<GLfloat>(0, 14.1421, 0)));

    // A line without a length doesn't have an angle
    PositionedLine point(Vec3D<GLfloat>(0, 0, 0), Vec3D<GLfloat>(0, 0, 0), 10);
    CHECK(near(get_vertex(point.get_vertices().data(), 3), Vec3D<GLfloat>(0, 10, 0)));
}

static void test_vertices_are_reused()
{
    // Changing the color doesn't change the vertices, but the position does
    Circle circle(Vec3D<GLfloat>(100, 50, 0), 10, 4);
    const GLfloat *vertices = circle.get_vertices();
    circle.set_fill_color(RED);
    CHECK(circle.get_vertices() == vertices);

    circle.set_position(Vec3D<GLfloat>(0, 0, 0));
    CHECK(near(get_vertex(circle.get_vertices(), 0), Vec3D<GLfloat>(0, 0, 0)));

    PositionedLine line(Vec3D<GLfloat>(0, 0, 0), Vec3D<GLfloat>(10, 0, 0));
    CHECK(near(get_vertex(line.get_vertices().data(), 1), Vec3D<GLfloat>(10, 0, 0)));
    line.set_end_position(Vec3D<GLfloat>(20, 0, 0));
    CHECK(near(get_vertex(line.get_vertices().data(), 1), Vec3D<GLfloat>(20, 0, 0)));
    line.set_width(3);
    CHECK(near(get_vertex(line.get_vertices().data(), 3), Vec3D<GLfloat>(0, 3, 0)));
}

static void test_rect_vertices()
{
    Rect rect(Vec3D<GLfloat>(10, 20, 0), 100, 50);
    CHECK(near(get_vertex(rect.get_vertices(), 0), Vec3D<GLfloat>(10, 20, 0)));
    CHECK(near(get_vertex(rect.get_vertices(), 2), Vec3D<GLfloat>(110, 70, 0)));

    // The outline can't be wider than the rectangle
    rect.set_outline_width(1000);
    CHECK(near(get_vertex(rect.get_vertices(), 5), Vec3D<GLfloat>(35, 45, 0)));

    rect.set_size(-5, 10);
    CHECK(rect.get_width() == 0);
    CHECK(rect.get_height() == 10);
}

static void test_contains()
{
    Rect rect(Vec3D<GLfloat>(10, 20, 0), 100, 50);
    CHECK(rect.contains(Vec2D<GLfloat>(10, 20)));
    CHECK(rect.contains(Vec2D<GLfloat>(60, 45)));
    CHECK(!rect.contains(Vec2D<GLfloat>(9, 45)));
    CHECK(!rect.contains(Vec2D<GLfloat>(60, 71)));

    Circle circle(Vec3D<GLfloat>(100, 100, 0), 10, 32);
    CHECK(circle.contains(Vec2D<GLfloat>(107, 107)));
    CHECK(!circle.contains(Vec2D<GLfloat>(108, 108)));
}

static void test_input()
{
    Input input;
    input.add_key(Keys::A, GLFW_PRESS);
    input.add_key(Keys::A, GLFW_RELEASE);
    input.add_key(Keys::B, GLFW_REPEAT);
    input.add_key(Keys::UNKNOWN, GLFW_PRESS);
    input.add_key(Keys::MOUSE_BUTTON_LEFT, GLFW_PRESS);
    input.add_scroll(1);
    input.add_scroll(2);

    // A key that was only down for a moment still counts, holding it doesn't
    CHECK(input.was_pressed(Keys::A));
    CHECK(!input.was_pressed(Keys::B));
    CHECK(!input.was_pressed(Keys::UNKNOWN));
    CHECK(!input.was_pressed(100000));
    CHECK(input.was_pressed(Keys::MOUSE_BUTTON_LEFT));
    CHECK(near(input.get_scroll(), 3));

    input.start_frame();
    CHECK(!input.was_pressed(Keys::A));
    CHECK(near(input.get_scroll(), 0));
}

static void test_breakout_launch()
{
    Breakout game;
    game.update(0.01);
    CHECK(!game.is_ball_moving());

    // The ball follows the paddle, and stays inside of the window
    game.move_paddle(300);
    CHECK(near(game.get_ball_position().x, 300));
    game.move_paddle(-1000);
    CHECK(near(game.get_ball_position().x, 60));

    double height = game.get_ball_position().y;
    game.launch();
    game.update(0.01);
    CHECK(game.is_ball_moving());
    CHECK(game.get_ball_position().y > height);
}

static void test_breakout_losing()
{
    Breakout game;

    // Never catch the ball
    for (int i = 0; i < 100000 && !game.is_over(); i++)
    {
        game.launch();
        game.move_paddle(game.get_ball_position().x < WINDOW_WIDTH / 2.0f ? WINDOW_WIDTH : 0);
        game.update(0.01);
    }

    CHECK(game.is_over());
    CHECK(game.get_lives() == 0);

    // It doesn't go on until it's restarted
    game.launch();
    CHECK(!game.is_ball_moving());
    game.restart();
    CHECK(!game.is_over());
    CHECK(game.get_lives() == Breakout::START_LIVES);
    CHECK(game.get_score() == 0);
}

static void test_breakout_winning()
{
    Breakout game;

    // Catch the ball with another part of the paddle every time, even on slow frames
    for (int i = 0; i < 100000 && !game.is_over(); i++)
    {
        const int OFFSETS = 97;
        game.launch();
        game.move_paddle(game.get_ball_position().x + i % OFFSETS - OFFSETS / 2.0f);
        game.update(i % 2 == 0 ? 0.01 : 1.0);

        Vec2D<GLfloat> ball = game.get_ball_position();
        CHECK(ball.x > -20 && ball.x < WINDOW_WIDTH + 20 && ball.y < WINDOW_HEIGHT + 20);
    }

    CHECK(game.is_over());
    CHECK(game.get_lives() == Breakout::START_LIVES);
    CHECK(game.get_score() == Breakout::BRICK_ROWS * Breakout::BRICKS_PER_ROW);
}

static void test_breakout_slow_frames()
{
    // Shoot straight up, and time it so that the ball ends up inside of a brick
    const double SLOW_FRAME = 0.025;
    const double OFFSET = 0.0117;
    const int MAX_FRAMES = 100;

    Breakout game;
    game.move_paddle(380);
    game.launch();
    game.update(OFFSET);

    for (int i = 0; i < MAX_FRAMES && game.get_score() == 0; i++)
    {
        game.update(SLOW_FRAME);
    }

    // It bounces back, instead of going through all of them
    double height = game.get_ball_position().y;
    CHECK(game.get_score() == 1);
    CHECK(height > 390);
    game.update(SLOW_FRAME);
    CHECK(game.get_ball_position().y < height);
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

static void test_drawing_rect(Window *window)
{
    Rect rect(Vec3D<GLfloat>(50, 60, 0), 100, 40);
    rect.set_fill_color(PINK);
    window->clear(BLACK);
    rect.draw();

    // It covers the exact pixels
    CHECK(pixel_is(50, 60, PINK));
    CHECK(pixel_is(149, 99, PINK));
    CHECK(pixel_is(49, 60, BLACK));
    CHECK(pixel_is(150, 99, BLACK));
    CHECK(pixel_is(50, 100, BLACK));

    // The outline is on the inside, and has corners
    rect.set_outline_color(BLUE);
    rect.set_outline_width(5);
    rect.draw();
    CHECK(pixel_is(50, 60, BLUE));
    CHECK(pixel_is(149, 99, BLUE));
    CHECK(pixel_is(54, 80, BLUE));
    CHECK(pixel_is(55, 80, PINK));

    // Only draw the outline
    rect.set_filled(false);
    window->clear(BLACK);
    rect.draw();
    CHECK(pixel_is(52, 80, BLUE));
    CHECK(pixel_is(100, 80, BLACK));
}

static void test_drawing_empty_circle(Window *window)
{
    Circle circle(Vec3D<GLfloat>(100, 100, 0), 50, 64);
    circle.set_outline_color(BLUE);
    circle.set_outline_width(3);
    circle.set_filled(false);

    window->clear(BLACK);
    circle.draw();
    CHECK(pixel_is(100, 100, BLACK));
    CHECK(pixel_is(150, 100, BLUE));
}

static void test_transparency(Window *window)
{
    Rect rect(Vec3D<GLfloat>(0, 0, 0), 100, 100);
    window->clear(BLACK);
    rect.set_fill_color(Color(200, 100, 0, 0));
    rect.draw();
    CHECK(pixel_is(50, 50, BLACK));

    rect.set_fill_color(Color(200, 100, 0, 128));
    rect.draw();
    CHECK(pixel_is(50, 50, Color(100, 50, 0)));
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

// Count the pixels of a column that aren't black
static int count_column(int x, int height)
{
    int count = 0;

    for (int y = 0; y < height; y++)
    {
        count += pixel_is(x, y, BLACK) ? 0 : 1;
    }

    return count;
}

// On a high DPI screen (e.g. on a Mac) every unit is two pixels. Nothing gets thinner there
static void test_high_dpi(Window *window)
{
    const int SIZE = 200;
    const int SCALE = 2;
    const int UNITS = SIZE / SCALE;
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    glOrtho(0, UNITS, 0, UNITS, 0, 1);

    PositionedLine line(Vec3D<GLfloat>(10, 50, 0), Vec3D<GLfloat>(90, 50, 0), 5);
    window->clear(BLACK);
    line.draw();
    CHECK(count_column(100, SIZE) == 5 * SCALE);

    Circle circle(Vec3D<GLfloat>(50, 50, 0), 30, 64);
    circle.set_filled(false);
    circle.set_outline_width(6);
    window->clear(BLACK);
    circle.draw();
    CHECK(abs(count_column(100, SIZE) - 6 * SCALE * 2) <= 2);

    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
}

static void test_keys(Window *window)
{
    // Nothing is pressed
    GLFWwindow *glfw_window = window->get_glfw_window();

    for (int key : {Keys::MOUSE_BUTTON_LEFT, Keys::MOUSE_BUTTON_MIDDLE, Keys::SPACE, Keys::A, Keys::UNKNOWN})
    {
        CHECK(!Keys::down(glfw_window, key));
        CHECK(Keys::released(glfw_window, key));
        CHECK(!window->is_down(key));
        CHECK(!window->was_pressed(key));
    }

    CHECK(glfwGetError(NULL) == GLFW_NO_ERROR);
}

// Send events the way GLFW does. Setting a callback returns the old one
static void test_events(Window *window)
{
    GLFWwindow *glfw_window = window->get_glfw_window();

    GLFWkeyfun on_key = glfwSetKeyCallback(glfw_window, nullptr);
    glfwSetKeyCallback(glfw_window, on_key);
    on_key(glfw_window, Keys::SPACE, 0, GLFW_PRESS, 0);
    CHECK(window->was_pressed(Keys::SPACE));

    GLFWmousebuttonfun on_mouse_button = glfwSetMouseButtonCallback(glfw_window, nullptr);
    glfwSetMouseButtonCallback(glfw_window, on_mouse_button);
    on_mouse_button(glfw_window, Keys::MOUSE_BUTTON_LEFT, GLFW_PRESS, 0);
    CHECK(window->was_pressed(Keys::MOUSE_BUTTON_LEFT));

    GLFWscrollfun on_scroll = glfwSetScrollCallback(glfw_window, nullptr);
    glfwSetScrollCallback(glfw_window, on_scroll);
    on_scroll(glfw_window, 0, 2);
    CHECK(near(window->get_scroll(), 2));

    // They are only there for one frame
    window->display();
    CHECK(!window->was_pressed(Keys::SPACE));
    CHECK(!window->was_pressed(Keys::MOUSE_BUTTON_LEFT));
    CHECK(near(window->get_scroll(), 0));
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
    CHECK(near(window->get_delta_time(), 0.02, 0.015));
}

static void test_title(Window *window)
{
    // Even before it's open
    std::string old_title = "Another title that is too long to be stored inside of the string";
    Window unopened(100, 100, old_title.c_str());
    old_title.assign(old_title.size(), ' ');
    CHECK(std::string(unopened.get_title()) ==
          "Another title that is too long to be stored inside of the string");

    // It opens with the newest title and size
    unopened.set_title("New");
    unopened.set_size(150, 100);
    unopened.set_width(160);
    unopened.set_height(120);
    CHECK(unopened.init());
    CHECK(std::string(unopened.get_title()) == "New");
    CHECK(unopened.get_width() == 160);
    CHECK(unopened.get_height() == 120);
    unopened.close();

    // The window keeps its own copy of the title
    {
        std::string title = "A title that is too long to be stored inside of the string";
        window->set_title(title.c_str());
    }

    CHECK(std::string(window->get_title()) == "A title that is too long to be stored inside of the string");
}

static void test_second_window(Window *window)
{
    // Each window draws its own frame
    Window second(100, 100, "Second");
    CHECK(!second.is_open());
    CHECK(second.init());
    window->clear(RED);
    second.clear(BLUE);
    CHECK(pixel_is(50, 50, BLUE));
    window->clear();
    CHECK(pixel_is(50, 50, RED));

    // Resizing a window doesn't make the other one draw in it
    second.set_size(150, 120);

    for (int i = 0; i < 20; i++)
    {
        glfwWaitEventsTimeout(0.01);
    }

    CHECK(glfwGetCurrentContext() == window->get_glfw_window());

    // One unit is still one pixel, also in the new corner. The driver resizes after a frame
    second.display();
    Rect corner(Vec3D<GLfloat>(140, 110, 0), 10, 10);
    second.clear(BLACK);
    corner.draw();
    CHECK(pixel_is(140, 110, WHITE));
    CHECK(pixel_is(149, 119, WHITE));
    CHECK(pixel_is(139, 110, BLACK));
    CHECK(pixel_is(140, 109, BLACK));

    // Closing a window doesn't close the other ones
    second.close();
    second.close();
    CHECK(!second.is_open());
    CHECK(window->is_open());

    // A window also closes when it goes out of scope
    {
        Window third(100, 100, "Third");
        CHECK(third.init());
    }

    CHECK(window->is_open());

    Vec2D<GLfloat> mouse_from_bottom = window->get_mouse();
    Vec2D<double> mouse = window->get_mouse_position();
    CHECK(near(mouse_from_bottom.x, mouse.x));
    CHECK(near(mouse_from_bottom.y, window->get_height() - mouse.y));
    CHECK(glfwGetError(NULL) == GLFW_NO_ERROR);
}

static void test_failed_window()
{
    // A window without a size can't be opened
    CHECK(!Window::open_context({0, 0, "Empty"},
                                [](Window *)
    {
    }));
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
    test_drawing_empty_circle(&window);
    test_drawing_rect(&window);
    test_transparency(&window);
    test_drawing_line(&window);
    test_high_dpi(&window);
    test_keys(&window);
    test_events(&window);
    test_framerate(&window);
    test_title(&window);
    test_second_window(&window);
    test_failed_window();

    window.close();
}

int main()
{
    test_math();
    test_chaining();

    test_circle_vertices();
    test_circle_sides();
    test_angled_line();
    test_line_vertices();
    test_rect_vertices();
    test_vertices_are_reused();
    test_contains();

    test_input();

    test_breakout_launch();
    test_breakout_losing();
    test_breakout_winning();
    test_breakout_slow_frames();

    test_window();

    bool passed = failures == 0;
    std::cout << (passed ? "All tests passed" : "Some tests failed") << std::endl;

    return passed ? 0 : 1;
}
