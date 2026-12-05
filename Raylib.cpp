
#include "raylib.h"
#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

// Game settings
struct GameConfig
{
    int width = 1000;
    int height = 600;
    int groundY = 530;

    float gravity = 450.0f;
    float launchStrength = 8.0f;
    float maxPull = 100.0f;
    float birdRadius = 22.0f;
    float shotTimeout = 5.0f;

    int maxAttempts = 3;
};

// Abstract parent class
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

public:
    Bird(Vector2 start, float r)
    {
        position = start;
        velocity = { 0, 0 };
        radius = r;
        flying = false;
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
        return true;
    }

    void SetPosition(Vector2 p)
    {
        position = p;
    }

    void Launch(Vector2 speed)
    {
        velocity = speed;
        flying = true;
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

    void Reset(Vector2 start)
    {
        position = start;
        velocity = { 0, 0 };
        flying = false;
    }

    void Draw() const override
    {
        // Body
        DrawCircleV(position, radius, RED);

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
            ORANGE);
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
        if (bird.IsFlying())
            return false;

        Vector2 mouse = GetMousePosition();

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
        }

        return false;
    }

    void Draw(const Bird& bird) const
    {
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

        if (!bird.IsFlying())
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

    // Prevent copying owned pointers
    Level(const Level&) = delete;
    Level& operator=(const Level&) = delete;

    ~Level()
    {
        for (GameObject* object : objects)
        {
            delete object;
        }
    }

    bool CheckCollision(const Bird& bird)
    {
        for (GameObject* object : objects)
        {
            if (!object->IsActive())
                continue;

            Block* block = dynamic_cast<Block*>(object);

            if (block != nullptr &&
                block->CheckHit(bird))
            {
                block->Destroy();
                return true;
            }

            Target* target =
                dynamic_cast<Target*>(object);

            if (target != nullptr &&
                target->CheckHit(bird))
            {
                target->Destroy();
                return true;
            }
        }

        return false;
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
            Block* block = dynamic_cast<Block*>(object);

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

// Background
void DrawBackground(const GameConfig& config)
{
    ClearBackground(SKYBLUE);

    // Sun
    DrawCircle(900, 100, 45, GOLD);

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

// Main function
int main()
{
    GameConfig config;

    InitWindow(
        config.width,
        config.height,
        "Crazy Bird Challenge");

    SetTargetFPS(60);

    Vector2 anchor = { 180, 410 };

    Bird bird(anchor, config.birdRadius);
    Slingshot slingshot(anchor);
    Level level;

    float shotTime = 0.0f;

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();

        // Aim and launch
        if (slingshot.Update(bird, config))
            shotTime = 0;

        // Flight and collision
        if (bird.IsFlying())
        {
            shotTime += dt;

            bool hit = false;

            // Small steps for better collision detection
            for (int i = 0; i < 4; i++)
            {
                bird.Update(dt / 4.0f, config.gravity);

                if (level.CheckCollision(bird))
                {
                    hit = true;
                    break;
                }

                Vector2 p = bird.GetPosition();

                if (p.y + bird.GetRadius() >= config.groundY ||
                    p.x - bird.GetRadius() > config.width ||
                    p.x + bird.GetRadius() < 0 ||
                    p.y + bird.GetRadius() < 0)
                {
                    hit = true;
                    break;
                }
            }

            if (hit || shotTime >= config.shotTimeout)
            {
                bird.Reset(anchor);
                slingshot.Reset();
                shotTime = 0;
            }
        }

        // Reset the level
        if (IsKeyPressed(KEY_R))
        {
            bird.Reset(anchor);
            slingshot.Reset();
            level.Reset();
            shotTime = 0;
        }

        BeginDrawing();

        DrawBackground(config);

        DrawText(
            "CRAZY BIRD CHALLENGE",
            260, 15, 35, MAROON);

        DrawText(
            "Checkpoint 1",
            20, 70, 22, DARKBLUE);

        DrawText(
            TextFormat("Targets Left: %i",
                level.GetTargetsLeft()),
            750, 70, 22, DARKBLUE);

        slingshot.Draw(bird);
        level.Draw();
        bird.Draw();

        DrawText(
            "Mouse: Drag and Release",
            20, 550, 18, WHITE);

        DrawText(
            "R: Reset   ESC: Exit",
            20, 575, 18, WHITE);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
