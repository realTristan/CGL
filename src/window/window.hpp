#ifndef WINDOW_HPP
#define WINDOW_HPP

#include <GLFW/glfw3.h>
#include <utils/color.hpp>
#include <utils/vector2d.hpp>
#include <algorithm>
#include <chrono>
#include <iostream>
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

    // GLFW is shared by all of the windows
    inline static int open_windows = 0;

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
     * @brief Keeps the projection correct when the window is resized.
     */
    void listen_for_resizes()
    {
        glfwSetWindowUserPointer(this->window, this);
        glfwSetFramebufferSizeCallback(this->window, Window::on_resize);
    }

    static void on_resize(GLFWwindow *glfw_window, int, int)
    {
        Window *window = static_cast<Window *>(glfwGetWindowUserPointer(glfw_window));
        glfwMakeContextCurrent(glfw_window);
        window->update_projection();
    }

public:
    int width;
    int height;
    const char *title;

    Window(int width, int height, const char *title)
    {
        this->width = width;
        this->height = height;
        this->title = title;
    }

    Window(WindowSettings settings) : Window(settings.width, settings.height, settings.title)
    {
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
            return 0;
        }

        if (!this->create_window())
        {
            Window::terminate_if_unused();

            return 0;
        }

        this->update_projection();
        this->listen_for_resizes();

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
     */
    static void open_context(WindowSettings settings, void (*func)(Window *window))
    {
        Window window(settings);

        if (!window.init())
        {
            return;
        }

        func(&window);
        window.close();
    }

    /**
     * @brief Checks if the window is open.
     *
     * @return true if the window is open, false otherwise.
     */
    bool is_open()
    {
        return !glfwWindowShouldClose(this->window);
    }

    /**
     * @brief Clears the color buffer.
     */
    void clear()
    {
        glClear(GL_COLOR_BUFFER_BIT);
    }

    /**
     * @brief Clears the color buffer with the specified color.
     *
     * @param color The color to clear the buffer with.
     */
    void clear(Color color)
    {
        glClearColor(color.r / MAX_COLOR, color.g / MAX_COLOR, color.b / MAX_COLOR, color.a / MAX_COLOR);
        this->clear();
    }

    /**
     * @brief Swaps the front and back buffers and polls for events.
     */
    void display()
    {
        glfwSwapBuffers(this->window);
        glfwPollEvents();
        this->limit_framerate();
    }

    /**
     * @brief Sets the framerate
     *
     * @param framerate The maximum frames per second, or 0 for no limit
     */
    void set_framerate(int framerate)
    {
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
        this->title = title;
        glfwSetWindowTitle(this->window, title);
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
        glfwSetWindowSize(this->window, width, height);
    }

    /**
     * @brief Sets the window's width.
     *
     * @param width The width
     */
    void set_width(int width)
    {
        this->width = width;
        glfwSetWindowSize(this->window, width, this->height);
    }

    /**
     * @brief Sets the window's height.
     *
     * @param height The height
     */
    void set_height(int height)
    {
        this->height = height;
        glfwSetWindowSize(this->window, this->width, height);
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
     * @return The position. The caller has to delete it
     */
    Vec2D<int> *get_position()
    {
        int x = 0;
        int y = 0;
        glfwGetWindowPos(this->window, &x, &y);

        return new Vec2D<int>(x, y);
    }

    /**
     * @brief Gets the position of the mouse relative to the window.
     *
     * @return the position of the mouse, from the top left. The caller has to delete it
     */
    Vec2D<double> *get_mouse_position()
    {
        double x = 0.0;
        double y = 0.0;
        glfwGetCursorPos(this->window, &x, &y);

        return new Vec2D<double>(x, y);
    }
};

#endif // WINDOW_HPP
