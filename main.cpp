#include "raylib.h"
#include "raymath.h"
#include "physac.h"

enum GameState
{
    MENU,
    PLAYING,
    PAUSED,
    WON
};

int main()
{
    GameState gameState = MENU;

    InitWindow(800, 450, "Crate Puzzle");
    InitAudioDevice();
    InitPhysics();

    Sound cratePushSound = LoadSound("audio/crate_push.wav");
    Sound victorySound = LoadSound("audio/victory.wav");

    SetTargetFPS(60);

    // Player physics body
    PhysicsBody playerBody = CreatePhysicsBodyRectangle(
        Vector2{ 400, 225 }, 40, 40, 1
    );

    playerBody->useGravity = false;
    playerBody->freezeOrient = true;

    // Static boundary walls
    CreatePhysicsBodyRectangle(Vector2{ 400, -10 }, 800, 20, 0);
    CreatePhysicsBodyRectangle(Vector2{ 400, 460 }, 800, 20, 0);
    CreatePhysicsBodyRectangle(Vector2{ -10, 225 }, 20, 450, 0);
    CreatePhysicsBodyRectangle(Vector2{ 810, 225 }, 20, 450, 0);

    // Crates
    PhysicsBody crates[3];

    crates[0] = CreatePhysicsBodyRectangle(Vector2{ 250, 150 }, 40, 40, 1);
    crates[1] = CreatePhysicsBodyRectangle(Vector2{ 550, 150 }, 40, 40, 10);
    crates[2] = CreatePhysicsBodyRectangle(Vector2{ 400, 330 }, 40, 40, 120);

    Rectangle targetZone = { 350, 180, 100, 100 };

    for (int i = 0; i < 3; i++)
    {
        crates[i]->useGravity = false;
        crates[i]->freezeOrient = true;
        crates[i]->restitution = 0.1f;
        crates[i]->staticFriction = 1.0f;
        crates[i]->dynamicFriction = 0.9f;
        crates[i]->velocity = Vector2{ 0, 0 };
    }

    float speed = 240.0f;
    float sprintSpeed = 400.0f;
    float soundCooldown = 0.0f;

    while (!WindowShouldClose())
    {
        int cratesInTarget = 0;

        if (gameState == PLAYING && IsKeyPressed(KEY_P))
        {
            gameState = PAUSED;
        }
        else if (gameState == PAUSED && IsKeyPressed(KEY_P))
        {
            gameState = PLAYING;
        }

        // GAME LOGIC
        if (gameState == PLAYING)
        {
            soundCooldown -= GetFrameTime();

            if (soundCooldown < 0.0f)
            {
                soundCooldown = 0.0f;
            }
                        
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

            // Player movement
            playerBody->velocity = Vector2Scale(
                direction,
                currentSpeed / 1000.0f
            );

            for (int i = 0; i < 3; i++)
            {
                if (CheckCollisionRecs(
                    Rectangle{ playerBody->position.x - 20,
                            playerBody->position.y - 20, 40, 40 },
                    Rectangle{ crates[i]->position.x - 20,
                            crates[i]->position.y - 20, 40, 40 }))
                {
                    if (IsKeyDown(KEY_W) || IsKeyDown(KEY_A) ||
                        IsKeyDown(KEY_S) || IsKeyDown(KEY_D))
                    {
                        if (soundCooldown <= 0.0f)
                        {
                            PlaySound(cratePushSound);
                            soundCooldown = 0.25f;
                        }
                    }
                }
            }

            // Count crates in target
            for (int i = 0; i < 3; i++)
            {
                if (CheckCollisionPointRec(crates[i]->position, targetZone))
                {
                    cratesInTarget++;
                }
            }

            // Slow down crates
            for (int i = 0; i < 3; i++)
            {
                crates[i]->velocity = Vector2Scale(
                    crates[i]->velocity,
                    0.98f
                );
            }

            // Reset crates
            if (IsKeyPressed(KEY_R))
            {
                crates[0]->position = Vector2{ 250, 150 };
                crates[1]->position = Vector2{ 550, 150 };
                crates[2]->position = Vector2{ 400, 330 };

                for (int i = 0; i < 3; i++)
                {
                    crates[i]->velocity = Vector2{ 0, 0 };
                }
            }
        }

        // WIN CONDITION
        if (cratesInTarget == 3 && gameState == PLAYING)
        {
            PlaySound(victorySound);
            gameState = WON;
        }

        // DRAWING
        BeginDrawing();

        if (gameState == MENU)
        {
            Rectangle playButton = { 340, 240, 120, 50 };

            ClearBackground(RAYWHITE);

            DrawText("CRATE PUZZLE", 280, 150, 40, DARKBLUE);

            DrawRectangleRec(playButton, LIGHTGRAY);
            DrawRectangleLinesEx(playButton, 2, DARKGRAY);
            DrawText("PLAY", 365, 250, 30, DARKGREEN);

            Rectangle quitButton = { 340, 310, 120, 50 };

            DrawRectangleRec(quitButton, LIGHTGRAY);
            DrawRectangleLinesEx(quitButton, 2, DARKGRAY);
            DrawText("QUIT", 370, 320, 30, MAROON);

            if (CheckCollisionPointRec(GetMousePosition(), quitButton) &&
                IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            {
                CloseWindow();
            }

            if (CheckCollisionPointRec(GetMousePosition(), playButton) &&
                IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            {
                gameState = PLAYING;
            }
        }
        else if (gameState == PAUSED)
        {
            ClearBackground(RAYWHITE);
            DrawText("PAUSED", 320, 170, 40, DARKBLUE);
            DrawText("Press P to resume", 285, 230, 20, DARKGRAY);

            Rectangle menuButton = { 340, 280, 120, 50 };

            DrawRectangleRec(menuButton, LIGHTGRAY);
            DrawRectangleLinesEx(menuButton, 2, DARKGRAY);
            DrawText("MENU", 370, 290, 25, DARKBLUE);

            if (CheckCollisionPointRec(GetMousePosition(), menuButton) &&
                IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            {
                gameState = MENU;

                // Reset player position
                playerBody->position = Vector2{ 400, 225 };
                playerBody->velocity = Vector2{ 0, 0 };

                // Reset crates
                crates[0]->position = Vector2{ 250, 150 };
                crates[1]->position = Vector2{ 550, 150 };
                crates[2]->position = Vector2{ 400, 330 };

                for (int i = 0; i < 3; i++)
                {
                    crates[i]->velocity = Vector2{ 0, 0 };
                }
            }
        }
        else if (gameState == PLAYING || gameState == WON)
        {
            ClearBackground(RAYWHITE);

            DrawRectangleRec(targetZone, GREEN);
            DrawRectangleLinesEx(targetZone, 3, DARKGREEN);

            // Player
            DrawRectangle(
                (int)(playerBody->position.x - 20),
                (int)(playerBody->position.y - 20),
                40, 40, BLUE
            );

            // Crates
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
            DrawText("R - Reset crates",
                     10, 35, 18, DARKGRAY);

            if (gameState == WON)
            {
                DrawText("YOU WIN!", 10, 70, 30, GREEN);

                Rectangle playAgainButton = { 320, 230, 160, 50 };

                DrawRectangleRec(playAgainButton, LIGHTGRAY);
                DrawRectangleLinesEx(playAgainButton, 2, DARKGRAY);
                DrawText("PLAY AGAIN", 325, 245, 20, DARKGREEN);

                if (CheckCollisionPointRec(GetMousePosition(), playAgainButton) &&
                    IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
                {
                    StopSound(victorySound);
                    
                    playerBody->position = Vector2{ 400, 225 };
                    playerBody->velocity = Vector2{ 0, 0 };

                    crates[0]->position = Vector2{ 250, 150 };
                    crates[1]->position = Vector2{ 550, 150 };
                    crates[2]->position = Vector2{ 400, 330 };

                    for (int i = 0; i < 3; i++)
                    {
                        crates[i]->velocity = Vector2{ 0, 0 };
                    }

                    gameState = PLAYING;
                }
            }
            else
            {
                DrawText(
                    TextFormat("Crates in target: %i/3", cratesInTarget),
                    10, 60, 20, DARKGRAY
                );
            }
        }

        EndDrawing();
    }

    UnloadSound(cratePushSound);
    UnloadSound(victorySound);
    ClosePhysics();
    CloseAudioDevice();
    CloseWindow();

    return 0;
}
