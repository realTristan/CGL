#ifndef UTILS_COLOR_HPP
#define UTILS_COLOR_HPP

#include <cstdlib>
#include <iterator>

#define RED Color(255, 0, 0)
#define GREEN Color(0, 255, 0)
#define BLUE Color(0, 0, 255)
#define WHITE Color(255, 255, 255)
#define BLACK Color(0, 0, 0)
#define YELLOW Color(255, 255, 0)
#define PURPLE Color(255, 0, 255)
#define CYAN Color(0, 255, 255)
#define ORANGE Color(255, 165, 0)
#define PINK Color(255, 192, 203)
#define MAGENTA Color(255, 0, 255)

// Color class
class Color
{
public:
    int r;
    int g;
    int b;
    int a; // 0 is transparent

    Color()
    {
        this->r = 0;
        this->g = 0;
        this->b = 0;
        this->a = 255;
    }

    Color(int r, int g, int b, int a = 255)
    {
        this->r = r;
        this->g = g;
        this->b = b;
        this->a = a;
    }
};

// Colors class
class Colors
{
public:
    // Generate a random rgb color
    static Color random_rgb()
    {
        int r = random_channel();
        int g = random_channel();
        int b = random_channel();

        return Color(r, g, b);
    }

    // Generate a random color from the constant colors. MAGENTA is the same as PURPLE
    static Color random_color()
    {
        const Color colors[] = {RED, GREEN, BLUE, YELLOW, CYAN, WHITE, ORANGE, PURPLE, PINK};

        return colors[rand() % std::size(colors)];
    }

private:
    static constexpr int CHANNEL_VALUES = 256; // 0 to 255

    static int random_channel()
    {
        return rand() % CHANNEL_VALUES;
    }
};

#endif // UTILS_COLOR_HPP
