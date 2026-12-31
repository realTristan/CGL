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
        int framebuffer_width, framebuffer_height;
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

        // Don't bother with less than a millisecond, since sleeping isn't that precise
        double now = glfwGetTime();
        double remaining = this->next_frame - now;

        if (remaining > 0.001)
        {
            std::this_thread::sleep_for(std::chrono::duration<double>(remaining));
        }

        // Start over after a slow frame, instead of rushing to catch up
        this->next_frame = std::max(this->next_frame, now) + this->frame_time;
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

    Window(WindowSettings settings)
    {
        this->width = settings.width;
        this->height = settings.height;
        this->title = settings.title;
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

        // Terminating GLFW closes every window, so wait until this was the last one
        open_windows--;

        if (open_windows == 0)
        {
            glfwTerminate();
        }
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

        // Create a new window
        this->window = glfwCreateWindow(this->width, this->height, this->title, NULL, NULL);

        if (!this->window)
        {
            if (open_windows == 0)
            {
                glfwTerminate();
            }

            return 0;
        }

        open_windows++;

        // Make the window's context current
        glfwMakeContextCurrent(this->window);
        this->update_projection();

        // Keep the projection correct when the window is resized
        glfwSetWindowUserPointer(this->window, this);
        glfwSetFramebufferSizeCallback(this->window,
                                       [](GLFWwindow *glfw_window, int, int)
        {
            glfwMakeContextCurrent(glfw_window);
            static_cast<Window *>(glfwGetWindowUserPointer(glfw_window))->update_projection();
        });

        // Print opengl version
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
        // initialize a new window
        Window *window = new Window(settings);

        if (!window->init())
        {
            delete window;

            return;
        }

        // run the provided function
        func(window);

        // close the window
        window->close();
        delete window;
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
        glClearColor(color.r / 255.0f, color.g / 255.0f, color.b / 255.0f, color.a / 255.0f);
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

        // The swap interval is the amount of screen refreshes that each frame lasts for. It
        // can't be exact on every screen, so limit_framerate waits for the rest of the time
        GLFWmonitor *monitor = glfwGetPrimaryMonitor();
        const GLFWvidmode *mode = monitor ? glfwGetVideoMode(monitor) : nullptr;
        glfwSwapInterval(mode ? std::max(mode->refreshRate / framerate, 1) : 1);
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
        int y;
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
        int x;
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
        int x, y;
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
        double x, y;
        glfwGetCursorPos(this->window, &x, &y);

        return new Vec2D<double>(x, y);
    }
};

#endif // WINDOW_HPP
