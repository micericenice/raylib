
#include "raylib.h"
#include "raymath.h"
#include "physac.h"

int main()
{
    InitWindow(800, 450, "raylib game");
    InitPhysics();
    SetTargetFPS(60);

    // Player physics body
    PhysicsBody playerBody = CreatePhysicsBodyRectangle(
        Vector2{ 400, 225 }, 40, 40, 1
    );

    playerBody->useGravity = false;
    playerBody->freezeOrient = true;

    // Static boundary walls (density 0)
    CreatePhysicsBodyRectangle(Vector2{ 400, -10 }, 800, 20, 0);
    CreatePhysicsBodyRectangle(Vector2{ 400, 460 }, 800, 20, 0);
    CreatePhysicsBodyRectangle(Vector2{ -10, 225 }, 20, 450, 0);
    CreatePhysicsBodyRectangle(Vector2{ 810, 225 }, 20, 450, 0);

    PhysicsBody crates[3];

    crates[0] = CreatePhysicsBodyRectangle(Vector2{ 250, 150 }, 40, 40, 1);
    crates[1] = CreatePhysicsBodyRectangle(Vector2{ 550, 150 }, 40, 40, 1);
    crates[2] = CreatePhysicsBodyRectangle(Vector2{ 400, 330 }, 40, 40, 1);

    for (int i = 0; i < 3; i++)
    {
        crates[i]->useGravity = false;
        crates[i]->freezeOrient = true;
        crates[i]->restitution = 0.1f;
    }

    float speed = 240.0f;
    float sprintSpeed = 400.0f;

    while (!WindowShouldClose())
    {
        float currentSpeed = speed;

        if (IsKeyDown(KEY_LEFT_SHIFT))
            currentSpeed = sprintSpeed;

        Vector2 direction = { 0, 0 };

        if (IsKeyDown(KEY_W)) direction.y -= 1;
        if (IsKeyDown(KEY_S)) direction.y += 1;
        if (IsKeyDown(KEY_A)) direction.x -= 1;
        if (IsKeyDown(KEY_D)) direction.x += 1;

        if (direction.x != 0 || direction.y != 0)
            direction = Vector2Normalize(direction);

        // Convert pixels per second to pixels per millisecond
        playerBody->velocity = Vector2Scale(
            direction,
            currentSpeed / 1000.0f
        );

        BeginDrawing();

        ClearBackground(RAYWHITE);

        DrawRectangle(
            (int)(playerBody->position.x - 20),
            (int)(playerBody->position.y - 20),
            40,
            40,
            BLUE
        );

        for (int i = 0; i < 3; i++)
        {
            DrawRectangle(
                (int)(crates[i]->position.x - 20),
                (int)(crates[i]->position.y - 20),
                40, 40, BROWN
            );

            DrawRectangleLines(
                (int)(crates[i]->position.x - 20),
                (int)(crates[i]->position.y - 20),
                40, 40, DARKBROWN
            );
        }

        DrawText("WASD to move | SHIFT to sprint",
                 10, 10, 20, DARKGRAY);

        EndDrawing();
    }

    ClosePhysics();
    CloseWindow();

    return 0;
}
