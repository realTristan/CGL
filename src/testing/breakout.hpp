#ifndef TESTING_BREAKOUT_HPP
#define TESTING_BREAKOUT_HPP

#include <window/window.hpp>
#include <window/keys.hpp>
#include <shapes/circle.hpp>
#include <shapes/rect.hpp>
#include <shapes/line/angled.hpp>
#include <testing/utils.hpp>

#include <utils/vector2d.hpp>
#include <utils/vector3d.hpp>
#include <utils/color.hpp>
#include <utils/math.h>

#include <math.h>
#include <algorithm>
#include <iterator>
#include <string>
#include <vector>

/**
 * @brief The rules of a small breakout game. This doesn't need a window until it's drawn.
 */
class Breakout
{
public:
    static constexpr int BRICK_ROWS = 6;
    static constexpr int BRICKS_PER_ROW = 10;
    static constexpr int START_LIVES = 3;

    Breakout()
    {
        this->ball.set_fill_color(WHITE);
        this->paddle.set_fill_color(CYAN);
        this->aim.set_color(YELLOW);
        this->restart();
    }

    /**
     * @brief Starts over, with every brick and life.
     */
    void restart()
    {
        this->bricks = Breakout::create_bricks();
        this->lives = START_LIVES;
        this->move_paddle(WINDOW_WIDTH / 2.0f);
        this->put_ball_on_paddle();
    }

    /**
     * @brief Moves the center of the paddle. It can't leave the window.
     *
     * @param x The x position of the center
     */
    void move_paddle(GLfloat x)
    {
        GLfloat left = std::clamp(x - PADDLE_WIDTH / 2, 0.0f, WINDOW_WIDTH - PADDLE_WIDTH);
        this->paddle.set_position(Vec3D<GLfloat>(left, PADDLE_Y, 0));

        if (this->is_aiming)
        {
            this->put_ball_on_paddle();
        }
    }

    GLfloat get_paddle_x()
    {
        return this->paddle.get_position().x + PADDLE_WIDTH / 2;
    }

    /**
     * @brief Shoots the ball where the line is pointing.
     */
    void launch()
    {
        if (this->is_aiming && !this->is_over())
        {
            double angle = this->aim.get_angle() * M_PI / HALF_TURN;
            this->velocity = Vec2D<GLfloat>(cos(angle), sin(angle)) * BALL_SPEED;
            this->is_aiming = false;
        }
    }

    /**
     * @brief Moves everything.
     *
     * @param delta_time How long the last frame took, in seconds
     */
    void update(double delta_time)
    {
        // The ball would go through the bricks if it moved too far at once
        GLfloat time_step = std::min(delta_time, MAX_TIME_STEP);

        if (this->is_aiming)
        {
            this->swing_aim(time_step);

            return;
        }

        this->move_ball(time_step);
        this->bounce_off_walls();
        this->bounce_off_paddle();
        this->bounce_off_bricks();

        if (this->get_ball_position().y < -BALL_RADIUS)
        {
            this->lose_life();
        }

        if (this->is_over())
        {
            this->put_ball_on_paddle();
        }
    }

    void draw()
    {
        for (Rect &brick : this->bricks)
        {
            brick.draw();
        }

        this->paddle.draw();
        this->ball.draw();
        this->draw_lives();

        if (this->is_aiming && !this->is_over())
        {
            this->aim.draw();
        }
    }

    /**
     * @brief Checks if the game is won or lost.
     */
    bool is_over() const
    {
        return this->lives == 0 || this->bricks.empty();
    }

    bool is_ball_moving() const
    {
        return !this->is_aiming;
    }

    int get_lives() const
    {
        return this->lives;
    }

    int get_score() const
    {
        return BRICK_ROWS * BRICKS_PER_ROW - (int)this->bricks.size();
    }

    Vec2D<GLfloat> get_ball_position()
    {
        Vec3D<GLfloat> position = this->ball.get_position();

        return Vec2D<GLfloat>(position.x, position.y);
    }

private:
    static constexpr double HALF_TURN = 180;       // Degrees
    static constexpr double MAX_TIME_STEP = 0.025; // Seconds

    static constexpr GLfloat BRICK_WIDTH = 70;
    static constexpr GLfloat BRICK_HEIGHT = 22;
    static constexpr GLfloat BRICK_SPACING = 8;
    static constexpr GLfloat BRICK_OUTLINE_WIDTH = 2;
    static constexpr GLfloat BRICKS_TOP = 540;

    static constexpr GLfloat PADDLE_WIDTH = 120;
    static constexpr GLfloat PADDLE_HEIGHT = 14;
    static constexpr GLfloat PADDLE_Y = 40;

    static constexpr GLfloat BALL_RADIUS = 8;
    static constexpr GLint BALL_SIDES = 32;
    static constexpr GLfloat BALL_SPEED = 420; // Pixels per second

    // The most that the paddle can turn the ball, in radians
    static constexpr GLfloat MAX_BOUNCE_ANGLE = 1;

    static constexpr GLfloat AIM_LENGTH = 60;
    static constexpr GLfloat AIM_WIDTH = 2;
    static constexpr GLfloat AIM_CENTER = 90;    // Degrees, straight up
    static constexpr GLfloat AIM_MAX_SWING = 60; // Degrees
    static constexpr GLfloat AIM_SPEED = 2;

    static constexpr GLfloat LIFE_RADIUS = 5;
    static constexpr GLfloat LIFE_SPACING = 18;

    std::vector<Rect> bricks;
    Rect paddle = Rect(Vec3D<GLfloat>(0, PADDLE_Y, 0), PADDLE_WIDTH, PADDLE_HEIGHT);
    Circle ball = Circle(Vec3D<GLfloat>(0, 0, 0), BALL_RADIUS, BALL_SIDES);
    AngledLine aim = AngledLine(Vec3D<GLfloat>(0, 0, 0), AIM_LENGTH, AIM_CENTER, AIM_WIDTH);

    Vec2D<GLfloat> velocity;
    GLfloat aim_time = 0;
    bool is_aiming = true;
    int lives = START_LIVES;

    static std::vector<Rect> create_bricks()
    {
        const Color COLORS[] = {RED, ORANGE, YELLOW, GREEN, BLUE, PURPLE};
        const GLfloat ROW_WIDTH = BRICKS_PER_ROW * (BRICK_WIDTH + BRICK_SPACING) - BRICK_SPACING;
        const GLfloat LEFT = (WINDOW_WIDTH - ROW_WIDTH) / 2;
        std::vector<Rect> bricks;

        for (int row = 0; row < BRICK_ROWS; row++)
        {
            for (int column = 0; column < BRICKS_PER_ROW; column++)
            {
                GLfloat x = LEFT + column * (BRICK_WIDTH + BRICK_SPACING);
                GLfloat y = BRICKS_TOP - row * (BRICK_HEIGHT + BRICK_SPACING);
                bricks.push_back(Breakout::create_brick(x, y, COLORS[row % std::size(COLORS)]));
            }
        }

        return bricks;
    }

    // Create a see-through brick with a solid outline
    static Rect create_brick(GLfloat x, GLfloat y, Color color)
    {
        const int FILL_ALPHA = 130;

        Rect brick(Vec3D<GLfloat>(x, y, 0), BRICK_WIDTH, BRICK_HEIGHT);
        brick.set_fill_color(Color(color.r, color.g, color.b, FILL_ALPHA));
        brick.set_outline_color(color);
        brick.set_outline_width(BRICK_OUTLINE_WIDTH);

        return brick;
    }

    void put_ball_on_paddle()
    {
        this->is_aiming = true;
        this->set_ball_position(Vec2D<GLfloat>(this->get_paddle_x(), PADDLE_Y + PADDLE_HEIGHT + BALL_RADIUS));
        this->aim.set_start_position(this->ball.get_position());
    }

    void set_ball_position(Vec2D<GLfloat> position)
    {
        this->ball.set_position(Vec3D<GLfloat>(position.x, position.y, 0));
    }

    // Swing the line from side to side
    void swing_aim(GLfloat time_step)
    {
        this->aim_time += time_step;
        this->aim.set_angle(AIM_CENTER + AIM_MAX_SWING * sin(this->aim_time * AIM_SPEED));
    }

    void move_ball(GLfloat time_step)
    {
        this->set_ball_position(this->get_ball_position() + this->velocity * time_step);
    }

    // There is no wall on the bottom
    void bounce_off_walls()
    {
        Vec2D<GLfloat> position = this->get_ball_position();

        if (position.x < BALL_RADIUS)
        {
            this->velocity.x = fabs(this->velocity.x);
        }
        else if (position.x > WINDOW_WIDTH - BALL_RADIUS)
        {
            this->velocity.x = -fabs(this->velocity.x);
        }

        if (position.y > WINDOW_HEIGHT - BALL_RADIUS)
        {
            this->velocity.y = -fabs(this->velocity.y);
        }
    }

    // Where the ball hits the paddle changes its direction
    void bounce_off_paddle()
    {
        if (this->velocity.y > 0 || !this->is_touching_ball(this->paddle))
        {
            return;
        }

        GLfloat offset = (this->get_ball_position().x - this->get_paddle_x()) / (PADDLE_WIDTH / 2);
        GLfloat angle = std::clamp(offset, -1.0f, 1.0f) * MAX_BOUNCE_ANGLE;
        this->velocity = Vec2D<GLfloat>(sin(angle), cos(angle)) * BALL_SPEED;
    }

    // Remove the first brick that is touched
    void bounce_off_bricks()
    {
        for (size_t i = 0; i < this->bricks.size(); i++)
        {
            if (this->is_touching_ball(this->bricks[i]))
            {
                this->bounce_off_brick(this->bricks[i]);
                this->bricks.erase(this->bricks.begin() + i);

                return;
            }
        }
    }

    // Bounce away from the side that was hit
    void bounce_off_brick(Rect &brick)
    {
        Vec2D<GLfloat> position = this->get_ball_position();
        Vec2D<GLfloat> offset = position - brick.get_closest_point(position);

        // After a slow frame the center can already be inside of the brick, so go back
        if (offset.x == 0 && offset.y == 0)
        {
            this->velocity *= -1;

            return;
        }

        if (fabs(offset.x) > fabs(offset.y))
        {
            this->velocity.x = copysign(this->velocity.x, offset.x);
        }
        else
        {
            this->velocity.y = copysign(this->velocity.y, offset.y);
        }
    }

    bool is_touching_ball(Rect &rect)
    {
        return this->ball.contains(rect.get_closest_point(this->get_ball_position()));
    }

    void lose_life()
    {
        this->lives--;
        this->put_ball_on_paddle();
    }

    // Draw a small ball for every life
    void draw_lives()
    {
        Circle life(Vec3D<GLfloat>(LIFE_SPACING, LIFE_SPACING, 0), LIFE_RADIUS, BALL_SIDES);
        life.set_fill_color(RED);

        for (int i = 0; i < this->lives; i++)
        {
            life.set_position(Vec3D<GLfloat>(LIFE_SPACING * (i + 1), LIFE_SPACING, 0));
            life.draw();
        }
    }
};

/**
 * @brief Plays breakout. Move with the mouse or the arrow keys, and launch the ball with
 * space or a click.
 */
class TestingBreakout
{
public:
    static int start(void)
    {
        Window window(WINDOW_WIDTH, WINDOW_HEIGHT, "Breakout");

        if (!window.init())
        {
            return -1;
        }

        window.set_framerate(FRAMERATE);
        TestingBreakout::play(&window);
        window.close();

        return 0;
    }

private:
    static constexpr GLfloat PADDLE_SPEED = 600; // Pixels per second

    static void play(Window *window)
    {
        Breakout game;
        GLfloat last_mouse_x = window->get_mouse().x;

        while (window->is_open() && !window->is_down(Keys::ESCAPE))
        {
            TestingBreakout::move_paddle(window, &game, &last_mouse_x);
            TestingBreakout::handle_buttons(window, &game);
            game.update(window->get_delta_time());

            window->clear(BLACK);
            game.draw();
            window->display();

            TestingBreakout::show_score(window, &game);
        }
    }

    // The mouse only moves the paddle when it's used, so that the keys work too
    static void move_paddle(Window *window, Breakout *game, GLfloat *last_mouse_x)
    {
        GLfloat mouse_x = window->get_mouse().x;

        if (mouse_x != *last_mouse_x)
        {
            game->move_paddle(mouse_x);
            *last_mouse_x = mouse_x;
        }

        GLfloat direction = TestingBreakout::get_direction(window);
        GLfloat distance = direction * PADDLE_SPEED * window->get_delta_time();
        game->move_paddle(game->get_paddle_x() + distance);
    }

    // Get where the keys are pointing: -1 is left, 1 is right
    static int get_direction(Window *window)
    {
        bool left = window->is_down(Keys::LEFT) || window->is_down(Keys::A);
        bool right = window->is_down(Keys::RIGHT) || window->is_down(Keys::D);

        return (int)right - (int)left;
    }

    static void handle_buttons(Window *window, Breakout *game)
    {
        if (!window->was_pressed(Keys::SPACE) && !window->was_pressed(Keys::MOUSE_BUTTON_LEFT))
        {
            return;
        }

        if (game->is_over())
        {
            game->restart();
        }
        else
        {
            game->launch();
        }
    }

    static std::string get_title(Breakout *game)
    {
        std::string title = "Breakout: " + std::to_string(game->get_score());

        return game->is_over() ? title + " (press space to start again)" : title;
    }

    // There is no text yet, so the score is in the title
    static void show_score(Window *window, Breakout *game)
    {
        std::string title = TestingBreakout::get_title(game);

        if (title != window->get_title())
        {
            window->set_title(title.c_str());
        }
    }
};

#endif // TESTING_BREAKOUT_HPP
