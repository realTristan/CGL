#ifndef WINDOW_HPP
#define WINDOW_HPP

#include <GLFW/glfw3.h>
#include <utils/color.hpp>
#include <utils/vector2d.hpp>
#include <window/input.hpp>
#include <window/keys.hpp>
#include <algorithm>
#include <chrono>
#include <iostream>
#include <string>
#include <thread>

/**
 * @brief The WindowSettings struct represents the settings for a GLFW window.
 */
typedef struct WindowSettings
{
    int width;
    int height;
    const char *title;
} WindowSettings;

/**
 * @brief The Window class represents a GLFW window with OpenGL context.
 */
class Window
{
private:
    static constexpr float MAX_COLOR = 255.0f;

    // Don't sleep for less than a millisecond, since sleeping isn't that precise
    static constexpr double MIN_SLEEP_TIME = 0.001;

    GLFWwindow *window = nullptr;

    // The time that each frame should take, or 0 if there is no limit
    double frame_time = 0.0;
    double next_frame = 0.0;

    // When the last frame was displayed, and how long it took
    double last_display = 0.0;
    double delta_time = 0.0;

    Input input;

    // A copy of the title, since the caller can delete theirs
    std::string title_copy;

    // GLFW is shared by all of the windows
    inline static int open_windows = 0;

    /**
     * @brief Sets the title that get_title returns.
     */
    void remember_title(const char *title)
    {
        this->title_copy = title;
        this->title = this->title_copy.c_str();
    }

    /**
     * @brief Makes everything draw in this window from now on, in case there are other ones.
     */
    void make_current()
    {
        if (glfwGetCurrentContext() != this->window)
        {
            glfwMakeContextCurrent(this->window);
        }
    }

    /**
     * @brief Makes one unit the size of one pixel, with (0, 0) at the bottom left.
     * This has to happen again whenever the size changes.
     */
    void update_projection()
    {
        // The framebuffer has more pixels than the window on high DPI screens
        int framebuffer_width = 0;
        int framebuffer_height = 0;
        glfwGetFramebufferSize(this->window, &framebuffer_width, &framebuffer_height);

        // A minimized window doesn't have a size
        if (framebuffer_width == 0 || framebuffer_height == 0)
        {
            return;
        }

        glfwGetWindowSize(this->window, &this->width, &this->height);
        glViewport(0, 0, framebuffer_width, framebuffer_height);

        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        glOrtho(0, this->width, 0, this->height, 0, 1);

        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
    }

    /**
     * @brief Waits until it's time for the next frame. This is called by display.
     */
    void limit_framerate()
    {
        if (this->frame_time == 0.0)
        {
            return;
        }

        double now = glfwGetTime();
        double remaining = this->next_frame - now;

        if (remaining > MIN_SLEEP_TIME)
        {
            std::this_thread::sleep_for(std::chrono::duration<double>(remaining));
        }

        // Start over after a slow frame, instead of rushing to catch up
        this->next_frame = std::max(this->next_frame, now) + this->frame_time;
    }

    /**
     * @brief Measures how long the frame took. This is called by display.
     */
    void update_delta_time()
    {
        double now = glfwGetTime();
        this->delta_time = now - this->last_display;
        this->last_display = now;
    }

    /**
     * @brief Gets how many screen refreshes each frame should last for.
     *
     * @param framerate The maximum frames per second
     */
    static int get_swap_interval(int framerate)
    {
        GLFWmonitor *monitor = glfwGetPrimaryMonitor();
        const GLFWvidmode *mode = monitor ? glfwGetVideoMode(monitor) : nullptr;

        return mode ? std::max(mode->refreshRate / framerate, 1) : 1;
    }

    /**
     * @brief Terminates GLFW after the last window. It closes every window, so it can't
     * happen before that.
     */
    static void terminate_if_unused()
    {
        if (open_windows == 0)
        {
            glfwTerminate();
        }
    }

    /**
     * @brief Prints why GLFW couldn't open the window.
     */
    static void print_error()
    {
        const char *description = nullptr;
        glfwGetError(&description);
        std::cerr << "Can't open the window: " << (description ? description : "unknown error") << std::endl;
    }

    /**
     * @brief Creates the GLFW window, and makes it current.
     *
     * @return true if successful, false otherwise.
     */
    bool create_window()
    {
        this->window = glfwCreateWindow(this->width, this->height, this->title, NULL, NULL);

        if (!this->window)
        {
            return false;
        }

        open_windows++;
        glfwMakeContextCurrent(this->window);

        return true;
    }

    /**
     * @brief Makes colors with an alpha below 255 see-through.
     */
    static void enable_transparency()
    {
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    }

    /**
     * @brief Keeps the projection correct when the window is resized, and remembers what
     * is pressed.
     */
    void listen_for_events()
    {
        glfwSetWindowUserPointer(this->window, this);
        glfwSetFramebufferSizeCallback(this->window, Window::on_resize);
        glfwSetKeyCallback(this->window, Window::on_key);
        glfwSetMouseButtonCallback(this->window, Window::on_mouse_button);
        glfwSetScrollCallback(this->window, Window::on_scroll);
    }

    /**
     * @brief Gets the window that an event belongs to.
     */
    static Window *from_glfw(GLFWwindow *glfw_window)
    {
        return static_cast<Window *>(glfwGetWindowUserPointer(glfw_window));
    }

    static void on_resize(GLFWwindow *glfw_window, int, int)
    {
        // Another window might be in the middle of its frame
        GLFWwindow *previous = glfwGetCurrentContext();
        Window *window = Window::from_glfw(glfw_window);
        window->make_current();
        window->update_projection();
        glfwMakeContextCurrent(previous);
    }

    static void on_key(GLFWwindow *glfw_window, int key, int, int action, int)
    {
        Window::from_glfw(glfw_window)->input.add_key(key, action);
    }

    static void on_mouse_button(GLFWwindow *glfw_window, int button, int action, int)
    {
        Window::from_glfw(glfw_window)->input.add_key(button, action);
    }

    static void on_scroll(GLFWwindow *glfw_window, double, double amount)
    {
        Window::from_glfw(glfw_window)->input.add_scroll(amount);
    }

public:
    int width;
    int height;
    const char *title;

    Window(int width, int height, const char *title)
    {
        this->width = width;
        this->height = height;
        this->remember_title(title);
    }

    Window(WindowSettings settings) : Window(settings.width, settings.height, settings.title)
    {
    }

    // GLFW keeps a pointer to the window, so it can't be copied
    Window(const Window &) = delete;
    Window &operator=(const Window &) = delete;

    ~Window()
    {
        this->close();
    }

    /**
     * @brief Closes the GLFW window and terminates GLFW.
     */
    void close()
    {
        if (!this->window)
        {
            return;
        }

        glfwDestroyWindow(this->window);
        this->window = nullptr;
        open_windows--;
        Window::terminate_if_unused();
    }

    /**
     * @brief Initializes GLFW and creates a new window with the specified width, height, and title.
     *
     * @return 1 if successful, 0 otherwise.
     */
    int init()
    {
        if (!glfwInit())
        {
            Window::print_error();

            return 0;
        }

        if (!this->create_window())
        {
            Window::print_error();
            Window::terminate_if_unused();

            return 0;
        }

        this->update_projection();
        this->listen_for_events();
        Window::enable_transparency();
        this->last_display = glfwGetTime();

        std::cout << "Running OpenGL " << glGetString(GL_VERSION) << std::endl;

        return 1;
    }

    /**
     * @brief Initializes GLFW and creates a new window with the specified settings.
     * The window can be accessed by the provided function. If the window can't be
     * created, then the function isn't called.
     *
     * @param settings The window settings.
     * @param func The lambda function to run after the window is initialized.
     * @return true if successful, false otherwise.
     */
    static bool open_context(WindowSettings settings, void (*func)(Window *window))
    {
        Window window(settings);

        if (!window.init())
        {
            return false;
        }

        func(&window);
        window.close();

        return true;
    }

    /**
     * @brief Checks if the window is open.
     *
     * @return true if the window is open, false otherwise.
     */
    bool is_open()
    {
        return this->window != nullptr && !glfwWindowShouldClose(this->window);
    }

    /**
     * @brief Clears the color buffer. Call this at the start of a frame, since everything is
     * drawn in the window that was cleared last.
     */
    void clear()
    {
        this->make_current();
        glClear(GL_COLOR_BUFFER_BIT);
    }

    /**
     * @brief Clears the color buffer with the specified color.
     *
     * @param color The color to clear the buffer with.
     */
    void clear(Color color)
    {
        this->make_current();
        glClearColor(color.r / MAX_COLOR, color.g / MAX_COLOR, color.b / MAX_COLOR, color.a / MAX_COLOR);
        this->clear();
    }

    /**
     * @brief Swaps the front and back buffers and polls for events.
     */
    void display()
    {
        glfwSwapBuffers(this->window);
        this->limit_framerate();
        this->update_delta_time();

        // Get the events last, so that the next frame uses the newest ones
        this->input.start_frame();
        glfwPollEvents();
    }

    /**
     * @brief Gets how long the last frame took. Multiply speeds with this, so that they
     * are the same at any framerate.
     *
     * @return The time in seconds
     */
    double get_delta_time()
    {
        return this->delta_time;
    }

    /**
     * @brief Checks if a key or mouse button is held down.
     *
     * @param key One of the numbers in Keys
     */
    bool is_down(int key)
    {
        return Keys::down(this->window, key);
    }

    /**
     * @brief Checks if a key or mouse button went down since the last frame. This is only
     * true once, no matter how long it's held down.
     *
     * @param key One of the numbers in Keys
     */
    bool was_pressed(int key)
    {
        return this->input.was_pressed(key);
    }

    /**
     * @brief Gets how far the mouse wheel moved since the last frame.
     *
     * @return The distance. Up is positive
     */
    double get_scroll()
    {
        return this->input.get_scroll();
    }

    /**
     * @brief Gets the position of the mouse in the same coordinates that the shapes use.
     *
     * @return The position of the mouse, from the bottom left
     */
    Vec2D<GLfloat> get_mouse()
    {
        double x = 0.0;
        double y = 0.0;
        glfwGetCursorPos(this->window, &x, &y);

        return Vec2D<GLfloat>(x, this->height - y);
    }

    /**
     * @brief Sets the framerate
     *
     * @param framerate The maximum frames per second, or 0 for no limit
     */
    void set_framerate(int framerate)
    {
        this->make_current();

        if (framerate <= 0)
        {
            this->frame_time = 0.0;
            glfwSwapInterval(0);

            return;
        }

        // This can't be exact on every screen, so limit_framerate waits for the rest of the time
        glfwSwapInterval(Window::get_swap_interval(framerate));
        this->frame_time = 1.0 / framerate;
        this->next_frame = glfwGetTime() + this->frame_time;
    }

    /**
     * @brief Sets the window's title.
     *
     * @param title The title
     */
    void set_title(const char *title)
    {
        this->remember_title(title);

        if (this->window)
        {
            glfwSetWindowTitle(this->window, this->title);
        }
    }

    /**
     * @brief Sets the window's width and height.
     *
     * @param width The width
     * @param height The height
     */
    void set_size(int width, int height)
    {
        this->width = width;
        this->height = height;

        // Before the window is open, init uses the size instead
        if (this->window)
        {
            glfwSetWindowSize(this->window, width, height);
        }
    }

    /**
     * @brief Sets the window's width.
     *
     * @param width The width
     */
    void set_width(int width)
    {
        this->set_size(width, this->height);
    }

    /**
     * @brief Sets the window's height.
     *
     * @param height The height
     */
    void set_height(int height)
    {
        this->set_size(this->width, height);
    }

    /**
     * @brief Sets the window's position.
     *
     * @param x The x position
     * @param y The y position
     */
    void set_position(int x, int y)
    {
        glfwSetWindowPos(this->window, x, y);
    }

    /**
     * @brief Sets the window's x position.
     *
     * @param x The x position
     */
    void set_position_x(int x)
    {
        int y = 0;
        glfwGetWindowPos(this->window, NULL, &y);
        glfwSetWindowPos(this->window, x, y);
    }

    /**
     * @brief Sets the window's y position.
     *
     * @param y The y position
     */
    void set_position_y(int y)
    {
        int x = 0;
        glfwGetWindowPos(this->window, &x, NULL);
        glfwSetWindowPos(this->window, x, y);
    }

    /**
     * @brief Gets the window's width.
     *
     * @return The width
     */
    int get_width()
    {
        return this->width;
    }

    /**
     * @brief Gets the window's height.
     *
     * @return The height
     */
    int get_height()
    {
        return this->height;
    }

    /**
     * @brief Gets the window's title.
     *
     * @return The title
     */
    const char *get_title()
    {
        return this->title;
    }

    /**
     * @brief Gets the GLFW window, e.g. to use with Keys.
     *
     * @return The GLFW window
     */
    GLFWwindow *get_glfw_window()
    {
        return this->window;
    }

    /**
     * @brief Gets the window's position.
     *
     * @return The position
     */
    Vec2D<int> get_position()
    {
        int x = 0;
        int y = 0;
        glfwGetWindowPos(this->window, &x, &y);

        return Vec2D<int>(x, y);
    }

    /**
     * @brief Gets the position of the mouse relative to the window.
     *
     * @return the position of the mouse, from the top left
     */
    Vec2D<double> get_mouse_position()
    {
        double x = 0.0;
        double y = 0.0;
        glfwGetCursorPos(this->window, &x, &y);

        return Vec2D<double>(x, y);
    }
};

#endif // WINDOW_HPP
