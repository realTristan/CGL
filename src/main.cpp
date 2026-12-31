#include <testing/breakout.hpp>
#include <testing/circle.hpp>
#include <testing/line_angled.hpp>
#include <testing/line_positioned.hpp>
#include <testing/rect.hpp>
#include <testing/window_context.hpp>

#include <iostream>
#include <string>

struct Demo
{
    std::string name;
    int (*start)();
};

// The first one is started when there is no name given
static const Demo DEMOS[] = {
    {"context", TestingWindowContext::start},
    {"circle", TestingCircle::start},
    {"rect", TestingRect::start},
    {"positioned-line", TestingPositionedLine::start},
    {"angled-line", TestingAngledLine::start},
    {"breakout", TestingBreakout::start},
};

// Find a demo by its name. Returns null if there is none
static const Demo *find_demo(const std::string &name)
{
    for (const Demo &demo : DEMOS)
    {
        if (demo.name == name)
        {
            return &demo;
        }
    }

    return nullptr;
}

static void print_unknown_demo(const std::string &name)
{
    std::cerr << "Unknown demo: " << name << std::endl;
    std::cerr << "The demos are:";

    for (const Demo &demo : DEMOS)
    {
        std::cerr << " " << demo.name;
    }

    std::cerr << std::endl;
}

// Run with the name of a demo, e.g. "main circle"
int main(int argc, char **argv)
{
    std::string name = argc > 1 ? argv[1] : DEMOS[0].name;
    const Demo *demo = find_demo(name);

    if (demo == nullptr)
    {
        print_unknown_demo(name);

        return 1;
    }

    return demo->start();
}
