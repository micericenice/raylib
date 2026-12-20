#include "raylib.h"

int main()
{
    InitWindow(800, 450, "raylib game");
    SetTargetFPS(60);

    Vector2 player = { 400, 225};

    float speed = 4.0f;

    while (!WindowShouldClose())
    {
        if(IsKeyDown(KEY_W)) player.y -= speed;
        if(IsKeyDown(KEY_S)) player.y += speed;
        if(IsKeyDown(KEY_A)) player.x -= speed;
        if(IsKeyDown(KEY_D)) player.x += speed;
        
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawRectangle(
            (int)player.x,
            (int)player.y,
            40,
            40,
            BLUE
        );
        DrawText("Hello, Raylib!", 280, 200, 30, DARKBLUE);
        EndDrawing();
    }

    CloseWindow();

    return 0;
    
}