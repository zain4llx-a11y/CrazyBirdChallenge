#include "raylib.h"

int main()
{
    InitWindow(1000, 600, "Crazy Bird Challenge");
    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        BeginDrawing();

        ClearBackground(SKYBLUE);

        DrawText("Crazy Bird Challenge",
            280, 250, 35, DARKBLUE);

        DrawRectangle(0, 530, 1000, 70, DARKGREEN);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}