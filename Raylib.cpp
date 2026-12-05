
#include "raylib.h"
#include <vector>
#include <cmath>

using namespace std;

// Crazy Bird Challenge - Checkpoint 3
// Special Ability: Speed Boost

// Game settings
struct GameConfig
{
    int width = 1000;
    int height = 600;
    int groundY = 530;
    int maxAttempts = 3;

    float gravity = 450.0f;
    float launchStrength = 8.0f;
    float maxPull = 100.0f;
    float birdRadius = 22.0f;
    float shotTimeout = 5.0f;

    // Special ability
    float boostMultiplier = 1.5f;
};

// Game states
enum GameState
{
    TITLE,
    AIMING,
    FLYING,
    PAUSED,
    WIN,
    LOSE
};

// Abstract base class
class GameObject
{
public:
    virtual void Draw() const = 0;
    virtual bool IsActive() const = 0;
    virtual ~GameObject() {}
};

// Bird class
class Bird : public GameObject
{
private:
    Vector2 position;
    Vector2 velocity;

    float radius;

    bool flying;
    bool active;
    bool boostUsed;

public:
    Bird(Vector2 start, float r)
    {
        position = start;
        velocity = { 0, 0 };
        radius = r;

        flying = false;
        active = true;
        boostUsed = false;
    }

    Vector2 GetPosition() const
    {
        return position;
    }

    float GetRadius() const
    {
        return radius;
    }

    bool IsFlying() const
    {
        return flying;
    }

    bool IsActive() const override
    {
        return active;
    }

    bool IsBoostUsed() const
    {
        return boostUsed;
    }

    void SetPosition(Vector2 p)
    {
        position = p;
    }

    void Launch(Vector2 speed)
    {
        velocity = speed;
        flying = true;
        boostUsed = false;
    }

    void Update(float dt, float gravity)
    {
        if (flying)
        {
            velocity.y += gravity * dt;

            position.x += velocity.x * dt;
            position.y += velocity.y * dt;
        }
    }

    // Increase speed once per shot
    void Boost(float multiplier)
    {
        if (flying && active && !boostUsed)
        {
            velocity.x *= multiplier;
            velocity.y *= multiplier;

            boostUsed = true;
        }
    }

    void Stop()
    {
        velocity = { 0, 0 };

        flying = false;
        active = false;
    }

    void Reset(Vector2 start)
    {
        position = start;
        velocity = { 0, 0 };

        flying = false;
        active = true;
        boostUsed = false;
    }

    void Draw() const override
    {
        if (!active)
            return;

        // Change color after using boost
        Color birdColor = RED;

        if (boostUsed)
        {
            birdColor = ORANGE;
        }

        // Body
        DrawCircleV(position, radius, birdColor);

        DrawCircleLines(
            (int)position.x,
            (int)position.y,
            radius, MAROON);

        // Belly
        DrawCircle(
            (int)position.x,
            (int)position.y + 9,
            11, BEIGE);

        // Eyes
        DrawCircle(
            (int)position.x,
            (int)position.y - 5,
            7, WHITE);

        DrawCircle(
            (int)position.x + 12,
            (int)position.y - 5,
            7, WHITE);

        DrawCircle(
            (int)position.x + 2,
            (int)position.y - 5,
            3, BLACK);

        DrawCircle(
            (int)position.x + 14,
            (int)position.y - 5,
            3, BLACK);

        // Eyebrows
        DrawLineEx(
            { position.x - 7, position.y - 14 },
            { position.x + 5, position.y - 10 },
            4, BLACK);

        DrawLineEx(
            { position.x + 8, position.y - 10 },
            { position.x + 18, position.y - 14 },
            4, BLACK);

        // Beak
        DrawTriangle(
            { position.x + 17, position.y },
            { position.x + 17, position.y + 12 },
            { position.x + 34, position.y + 6 },
            YELLOW);
    }
};

// Slingshot class
class Slingshot
{
private:
    Vector2 anchor;
    bool dragging;

public:
    Slingshot(Vector2 start)
    {
        anchor = start;
        dragging = false;
    }

    void Reset()
    {
        dragging = false;
    }

    bool Update(Bird& bird, const GameConfig& config)
    {
        if (bird.IsFlying() || !bird.IsActive())
            return false;

        Vector2 mouse = GetMousePosition();

        // Select the bird
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            if (CheckCollisionPointCircle(
                mouse,
                bird.GetPosition(),
                bird.GetRadius()))
            {
                dragging = true;
            }
        }

        if (dragging)
        {
            Vector2 pull;

            pull.x = mouse.x - anchor.x;
            pull.y = mouse.y - anchor.y;

            // Pull backwards
            if (pull.x > 0)
                pull.x = 0;

            float distance = sqrt(
                pull.x * pull.x +
                pull.y * pull.y);

            // Limit the pull distance
            if (distance > config.maxPull)
            {
                pull.x *= config.maxPull / distance;
                pull.y *= config.maxPull / distance;
            }

            bird.SetPosition({
                anchor.x + pull.x,
                anchor.y + pull.y
                });

            // Release the bird
            if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
            {
                dragging = false;

                if (distance < 2.0f)
                {
                    bird.Reset(anchor);
                    return false;
                }

                Vector2 p = bird.GetPosition();

                Vector2 speed = {
                    (anchor.x - p.x) *
                    config.launchStrength,

                    (anchor.y - p.y) *
                    config.launchStrength
                };

                bird.Launch(speed);

                return true;
            }
            else if (!IsMouseButtonDown(MOUSE_BUTTON_LEFT))
            {
                dragging = false;
                bird.Reset(anchor);
            }
        }

        return false;
    }

    void Draw(const Bird& bird) const
    {
        // Wooden slingshot
        DrawLineEx(
            { anchor.x, anchor.y + 120 },
            { anchor.x, anchor.y + 25 },
            18, BROWN);

        DrawLineEx(
            { anchor.x, anchor.y + 25 },
            { anchor.x - 25, anchor.y - 20 },
            15, BROWN);

        DrawLineEx(
            { anchor.x, anchor.y + 25 },
            { anchor.x + 25, anchor.y - 20 },
            15, BROWN);

        // Rubber bands
        if (!bird.IsFlying() && bird.IsActive())
        {
            DrawLineEx(
                { anchor.x - 25, anchor.y - 20 },
                bird.GetPosition(),
                6, DARKBROWN);

            DrawLineEx(
                { anchor.x + 25, anchor.y - 20 },
                bird.GetPosition(),
                6, DARKBROWN);
        }
    }
};

// Block class
class Block : public GameObject
{
private:
    Rectangle rect;
    bool active;

public:
    Block(float x, float y, float w, float h)
    {
        rect = { x, y, w, h };
        active = true;
    }

    bool IsActive() const override
    {
        return active;
    }

    bool CheckHit(const Bird& bird) const
    {
        return active &&
            CheckCollisionCircleRec(
                bird.GetPosition(),
                bird.GetRadius(),
                rect);
    }

    void Destroy()
    {
        active = false;
    }

    void Reset()
    {
        active = true;
    }

    void Draw() const override
    {
        if (active)
        {
            DrawRectangleRec(rect, BROWN);
            DrawRectangleLinesEx(rect, 3, DARKBROWN);

            DrawLine(
                (int)rect.x + 5,
                (int)rect.y + 5,
                (int)(rect.x + rect.width - 5),
                (int)rect.y + 5,
                BEIGE);
        }
    }
};

// Target class
class Target : public GameObject
{
private:
    Vector2 position;
    float radius;
    bool active;

public:
    Target(float x, float y)
    {
        position = { x, y };
        radius = 24.0f;
        active = true;
    }

    bool IsActive() const override
    {
        return active;
    }

    bool CheckHit(const Bird& bird) const
    {
        return active &&
            CheckCollisionCircles(
                bird.GetPosition(),
                bird.GetRadius(),
                position,
                radius);
    }

    void Destroy()
    {
        active = false;
    }

    void Reset()
    {
        active = true;
    }

    void Draw() const override
    {
        if (!active)
            return;

        // Ears
        DrawCircle(
            (int)position.x - 14,
            (int)position.y - 20,
            8, DARKGREEN);

        DrawCircle(
            (int)position.x + 14,
            (int)position.y - 20,
            8, DARKGREEN);

        // Body
        DrawCircleV(position, radius, LIME);

        DrawCircleLines(
            (int)position.x,
            (int)position.y,
            radius, DARKGREEN);

        // Eyes
        DrawCircle(
            (int)position.x - 9,
            (int)position.y - 7,
            6, WHITE);

        DrawCircle(
            (int)position.x + 9,
            (int)position.y - 7,
            6, WHITE);

        DrawCircle(
            (int)position.x - 9,
            (int)position.y - 7,
            2, BLACK);

        DrawCircle(
            (int)position.x + 9,
            (int)position.y - 7,
            2, BLACK);

        // Nose
        DrawEllipse(
            (int)position.x,
            (int)position.y + 8,
            12, 8, GREEN);

        DrawCircle(
            (int)position.x - 4,
            (int)position.y + 8,
            2, DARKGREEN);

        DrawCircle(
            (int)position.x + 4,
            (int)position.y + 8,
            2, DARKGREEN);
    }
};

// Level class
class Level
{
private:
    vector<GameObject*> objects;

public:
    Level()
    {
        // Five wooden blocks
        objects.push_back(
            new Block(600, 510, 90, 20));

        objects.push_back(
            new Block(690, 510, 20, 20));

        objects.push_back(
            new Block(780, 510, 80, 20));

        objects.push_back(
            new Block(900, 420, 25, 110));

        objects.push_back(
            new Block(865, 400, 95, 20));

        // Three targets
        objects.push_back(new Target(620, 465));
        objects.push_back(new Target(800, 350));
        objects.push_back(new Target(910, 365));
    }

    Level(const Level&) = delete;
    Level& operator=(const Level&) = delete;

    // Delete allocated objects
    ~Level()
    {
        for (GameObject* object : objects)
        {
            delete object;
        }
    }

    // Collision and scoring
    int CheckCollision(const Bird& bird)
    {
        for (GameObject* object : objects)
        {
            if (!object->IsActive())
                continue;

            Block* block =
                dynamic_cast<Block*>(object);

            if (block != nullptr &&
                block->CheckHit(bird))
            {
                block->Destroy();
                return 10;
            }

            Target* target =
                dynamic_cast<Target*>(object);

            if (target != nullptr &&
                target->CheckHit(bird))
            {
                target->Destroy();
                return 100;
            }
        }

        return 0;
    }

    int GetTargetsLeft() const
    {
        int count = 0;

        for (GameObject* object : objects)
        {
            Target* target =
                dynamic_cast<Target*>(object);

            if (target != nullptr &&
                target->IsActive())
            {
                count++;
            }
        }

        return count;
    }

    void Reset()
    {
        for (GameObject* object : objects)
        {
            Block* block =
                dynamic_cast<Block*>(object);

            if (block != nullptr)
                block->Reset();

            Target* target =
                dynamic_cast<Target*>(object);

            if (target != nullptr)
                target->Reset();
        }
    }

    void Draw() const
    {
        for (GameObject* object : objects)
        {
            if (object->IsActive())
                object->Draw();
        }
    }
};

// Game class
class Game
{
private:
    GameConfig config;
    Vector2 anchor;

    Bird bird;
    Slingshot slingshot;
    Level level;

    int score;
    int attempts;
    float shotTime;

    GameState state;
    GameState previousState;

public:
    Game()
        : anchor{ 180, 410 },
        bird(anchor, config.birdRadius),
        slingshot(anchor)
    {
        score = 0;
        attempts = config.maxAttempts;
        shotTime = 0;

        state = TITLE;
        previousState = AIMING;
    }

    void Reset()
    {
        score = 0;
        attempts = config.maxAttempts;
        shotTime = 0;

        bird.Reset(anchor);
        slingshot.Reset();
        level.Reset();

        state = TITLE;
        previousState = AIMING;
    }

    // End the current shot
    void EndShot()
    {
        bird.Stop();
        slingshot.Reset();
        shotTime = 0;

        if (level.GetTargetsLeft() == 0)
        {
            state = WIN;
        }
        else if (attempts == 0)
        {
            state = LOSE;
        }
        else
        {
            bird.Reset(anchor);
            state = AIMING;
        }
    }

    void Update(float dt)
    {
        // Restart
        if (IsKeyPressed(KEY_R))
        {
            Reset();
            return;
        }

        // Start game
        if (state == TITLE)
        {
            if (IsKeyPressed(KEY_ENTER))
            {
                state = AIMING;
            }

            return;
        }

        // Pause and resume
        if (IsKeyPressed(KEY_P))
        {
            if (state == PAUSED)
            {
                state = previousState;
                return;
            }
            else if (state == AIMING ||
                state == FLYING)
            {
                previousState = state;

                if (state == AIMING)
                {
                    bird.Reset(anchor);
                    slingshot.Reset();
                }

                state = PAUSED;
                return;
            }
        }

        if (state == PAUSED ||
            state == WIN ||
            state == LOSE)
        {
            return;
        }

        // Aim and launch
        if (state == AIMING)
        {
            if (attempts > 0 &&
                slingshot.Update(bird, config))
            {
                attempts--;
                shotTime = 0;
                state = FLYING;
            }
        }

        // Bird flight
        if (state == FLYING)
        {
            // Stage 2: Speed Boost
            if (IsKeyPressed(KEY_SPACE))
            {
                bird.Boost(config.boostMultiplier);
            }

            shotTime += dt;

            // Small steps for collision detection
            for (int i = 0; i < 8; i++)
            {
                bird.Update(
                    dt / 8.0f,
                    config.gravity);

                int points =
                    level.CheckCollision(bird);

                if (points > 0)
                {
                    score += points;
                    EndShot();
                    return;
                }

                Vector2 p = bird.GetPosition();
                float r = bird.GetRadius();

                // Ground or screen boundary
                if (p.y + r >= config.groundY ||
                    p.x - r > config.width ||
                    p.x + r < 0 ||
                    p.y + r < 0)
                {
                    EndShot();
                    return;
                }
            }

            // Flight timeout
            if (shotTime >= config.shotTimeout)
            {
                EndShot();
            }
        }
    }

    // Background
    void DrawBackground() const
    {
        ClearBackground(SKYBLUE);

        // Sun
        DrawCircle(900, 140, 45, GOLD);

        // Clouds
        DrawCircle(300, 120, 30, WHITE);
        DrawCircle(340, 105, 40, WHITE);
        DrawCircle(380, 120, 30, WHITE);

        DrawCircle(600, 140, 30, WHITE);
        DrawCircle(640, 125, 40, WHITE);
        DrawCircle(680, 140, 30, WHITE);

        // Hills
        DrawCircle(100, 550, 130, LIME);
        DrawCircle(350, 570, 150, GREEN);
        DrawCircle(650, 560, 140, LIME);
        DrawCircle(950, 570, 150, GREEN);

        // Ground
        DrawRectangle(
            0, config.groundY,
            config.width, 70, BROWN);

        DrawRectangle(
            0, config.groundY,
            config.width, 12, DARKGREEN);
    }

    void DrawCenteredText(
        const char* text,
        int y,
        int size,
        Color color) const
    {
        int x = (config.width -
            MeasureText(text, size)) / 2;

        DrawText(text, x, y, size, color);
    }

    void Draw() const
    {
        DrawBackground();

        // Game title
        DrawCenteredText(
            "CRAZY BIRD CHALLENGE",
            15, 35, MAROON);

        // Score
        DrawText(
            TextFormat("Score: %i", score),
            20, 70, 24, DARKBLUE);

        // Attempts
        DrawText(
            TextFormat("Attempts: %i", attempts),
            410, 70, 24, DARKBLUE);

        // Remaining targets
        DrawText(
            TextFormat("Targets Left: %i",
                level.GetTargetsLeft()),
            750, 70, 22, DARKBLUE);

        DrawText(
            "Checkpoint 3",
            20, 105, 18, DARKBLUE);

        // Special ability status
        if (state != WIN && state != LOSE)
        {
            if (bird.IsBoostUsed())
            {
                DrawText(
                    "Boost: Used",
                    410, 105, 20, MAROON);
            }
            else
            {
                DrawText(
                    "Boost: Ready",
                    410, 105, 20, DARKGREEN);
            }
        }

        // Game objects
        slingshot.Draw(bird);
        level.Draw();
        bird.Draw();

        // Controls
        DrawText(
            "Mouse: Drag and Release",
            20, 550, 18, WHITE);

        DrawText(
            "P: Pause   R: Restart   ESC: Exit",
            20, 575, 18, WHITE);

        DrawText(
            "SPACE: Speed Boost",
            720, 550, 18, WHITE);

        // Title screen
        if (state == TITLE)
        {
            DrawRectangle(
                230, 180, 540, 250,
                Fade(BLACK, 0.85f));

            DrawCenteredText(
                "CRAZY BIRD CHALLENGE",
                200, 30, YELLOW);

            DrawCenteredText(
                "Destroy all three targets!",
                250, 24, WHITE);

            DrawCenteredText(
                "You have three attempts",
                290, 22, WHITE);

            DrawCenteredText(
                "SPACE: Boost once per shot",
                330, 20, ORANGE);

            DrawCenteredText(
                "Press ENTER to Start",
                380, 25, LIME);
        }

        // Pause screen
        else if (state == PAUSED)
        {
            DrawRectangle(
                300, 200, 400, 180,
                Fade(BLACK, 0.85f));

            DrawCenteredText(
                "PAUSED",
                230, 40, YELLOW);

            DrawCenteredText(
                "Press P to Resume",
                310, 25, WHITE);
        }

        // Win screen
        else if (state == WIN)
        {
            DrawRectangle(
                270, 180, 460, 240,
                Fade(BLACK, 0.85f));

            DrawCenteredText(
                "YOU WIN!",
                210, 45, LIME);

            DrawCenteredText(
                "All targets destroyed!",
                275, 24, WHITE);

            DrawCenteredText(
                TextFormat("Final Score: %i", score),
                320, 25, YELLOW);

            DrawCenteredText(
                "Press R to Restart",
                370, 22, WHITE);
        }

        // Lose screen
        else if (state == LOSE)
        {
            DrawRectangle(
                270, 180, 460, 240,
                Fade(BLACK, 0.85f));

            DrawCenteredText(
                "GAME OVER",
                210, 45, RED);

            DrawCenteredText(
                "No attempts left!",
                275, 24, WHITE);

            DrawCenteredText(
                TextFormat("Final Score: %i", score),
                320, 25, YELLOW);

            DrawCenteredText(
                "Press R to Try Again",
                370, 22, WHITE);
        }
    }
};

// Main function
int main()
{
    GameConfig config;

    InitWindow(
        config.width,
        config.height,
        "Crazy Bird Challenge");

    SetTargetFPS(60);

    Game game;

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();

        game.Update(dt);

        BeginDrawing();

        game.Draw();

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
