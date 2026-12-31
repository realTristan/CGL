#include <testing/circle.hpp>
#include <testing/line_angled.hpp>
#include <testing/line_positioned.hpp>
#include <testing/window_context.hpp>

#include <iostream>
#include <string>

// Run with the name of a test, e.g. "main circle". Without a name, the window context
// test is started
int main(int argc, char **argv)
{
    std::string name = argc > 1 ? argv[1] : "context";

    /////////////////
    //    Tests    //
    /////////////////

    if (name == "context")
    {
        TestingWindowContext::start();

        return 0;
    }

    if (name == "circle")
    {
        return TestingCircle::start();
    }

    if (name == "positioned-line")
    {
        return TestingPositionedLine::start();
    }

    if (name == "angled-line")
    {
        return TestingAngledLine::start();
    }

    std::cerr << "Unknown test: " << name << std::endl
              << "The tests are: context circle positioned-line angled-line" << std::endl;
    return 1;
}
