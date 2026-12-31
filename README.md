# CGL ![Stars](https://img.shields.io/github/stars/realTristan/CGL?color=brightgreen) ![Watchers](https://img.shields.io/github/watchers/realTristan/CGL?label=Watchers)

![breakout: a small game that is made with CGL](.github/breakout.webp)

<p>
  <img src=".github/circle.webp" width="400" alt="The circle demo">
  <img src=".github/rect.webp" width="400" alt="The rect demo">
</p>

### Lines of Code
`1914`

# Build
CGL is only headers, so to use it put `src` in your include path and link to GLFW and OpenGL.

You need a C++20 compiler and [CMake](https://cmake.org/download/) to run the demos. These work on Windows, macOS and Linux:

```
cmake -B out
cmake --build out --config Release --target run
```

If GLFW 3.3 or newer isn't installed, then CMake downloads and builds GLFW 3.4.

- **Windows**: Visual Studio 2022 or MinGW. For MinGW, add `-G "MinGW Makefiles"` to the first command.
- **macOS**: `xcode-select --install`, then `brew install cmake`
- **Linux**: `sudo apt install g++ cmake libgl-dev libglfw3-dev`. Without `libglfw3-dev`, GLFW needs `xorg-dev` to build.

To run another demo, use `./out/cgl-demo circle`. They are `context` (default), `circle`, `rect`, `positioned-line`, `angled-line` and `breakout`.

`breakout` is a small game that uses everything together. Move with the mouse or the arrow keys, and launch the ball with space or a click.

`make` builds and runs it without CMake (`make DEMO=circle` for another demo). On Windows it uses the GLFW 3.3.8 files in this repository, and on macOS it needs `brew install glfw pkg-config`.

# Tests
`make test`, or with CMake:

```
cmake --build out --config Release
ctest --test-dir out -C Release
```

The drawing tests are skipped if there isn't a screen.

# Example
```cpp
Window::open_context({800, 600, "Example"}, [](Window *window) {
    window->set_framerate(60);

    Circle circle(Vec3D<GLfloat>(400, 300, 0), 40, 128);
    circle.set_fill_color(RED);

    Rect rect(Vec3D<GLfloat>(350, 100, 0), 100, 50);
    rect.set_outline_color(BLUE);
    rect.set_outline_width(5);
    rect.set_filled(false);

    while (window->is_open())
    {
        // Follow the mouse while the left button is held down
        if (window->is_down(Keys::MOUSE_BUTTON_LEFT))
        {
            Vec2D<GLfloat> mouse = window->get_mouse();
            circle.set_position(Vec3D<GLfloat>(mouse.x, mouse.y, 0));
        }

        if (window->was_pressed(Keys::SPACE))
        {
            circle.set_fill_color(Colors::random_color());
        }

        window->clear(BLACK);
        rect.draw();
        circle.draw();
        window->display();
    }
});
```

- (0, 0) is the bottom left, and one unit is one pixel.
- `is_down` is true for as long as a key or mouse button is held, and `was_pressed` only for one frame. `get_scroll` is for the mouse wheel.
- Multiply speeds by `window->get_delta_time()`, so that they are the same at any framerate.
- The vertices are only created again after a shape has changed.
- The last number of a color is its alpha: `Color(255, 0, 0, 128)` is half see-through.

# Todo
- [X] Circles, Filled, Line
- [X] Window, Window Framerate, More Functions
- [X] Lines, Angled, Positioned
- [X] Keys, Mouse Buttons, IsPressed
- [X] Discrete Window Contexts
- [X] Rects, Filled, Line
- [X] Mouse Position, Wheel, Transparent Colors
- [ ] Polygons
- [ ] Images
- [ ] Text

# Style
`make format` formats the code, and `make lint` checks it (including missing curly brackets). They need `clang-format` and `clang-tidy`.

# License
MIT License

Copyright (c) 2023 Tristan

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
