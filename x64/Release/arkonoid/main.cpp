#include "raylib.h"
#include <stdio.h>
#include <stdlib.h>

//----------------------------------------------------------------------------------
// Some Defines
//----------------------------------------------------------------------------------
#define LINES_OF_BRICKS         6
#define BRICKS_PER_LINE         20
#define BRICK_GAP               5
#define PLAYER_MAX_LIFE         3

//----------------------------------------------------------------------------------
// Types and Structures Definition
//----------------------------------------------------------------------------------
typedef struct Player {
    Vector2 position;
    Vector2 size;
    int life;
} Player;

typedef struct Ball {
    Vector2 position;
    Vector2 speed;
    int radius;
    bool active;
} Ball;

typedef struct Brick {
    Vector2 position;
    bool active;
    Color color;
} Brick;

//------------------------------------------------------------------------------------
// Global Variables Declaration
//------------------------------------------------------------------------------------
static const int screenWidth = 1200;
static const int screenHeight = 800;

static bool gameOver = false;
static bool pause = false;
static int score = 0;
static int highScore = 0;

static int gameLevel = 0; // 0 = Home Page, 1 = Easy, 2 = Intermediate, 3 = Hard

static Player player = { 0 };
static Ball ball = { 0 };
static Brick brick[LINES_OF_BRICKS][BRICKS_PER_LINE] = { 0 };
static Vector2 brickSize = { 0 };

// Sound effects
static Sound brickHitSound;
static Sound paddleHitSound;
static Sound gameOverSound;

// Colors for bricks
static Color brickColors[4] = { GRAY, YELLOW, PINK, RED };

//------------------------------------------------------------------------------------
// Module Functions Declaration (local)
//------------------------------------------------------------------------------------
static void InitGame(void);
static void UpdateGame(void);
static void DrawGame(void);
static void UnloadGame(void);
static void DrawHomePage(void);
static void UpdateDrawFrame(void);

//------------------------------------------------------------------------------------
// Program main entry point
//------------------------------------------------------------------------------------
int main(void)
{
    InitWindow(screenWidth, screenHeight, "Brick Breaker Game with Difficulty Levels");
    InitAudioDevice();

    // Load sound effects
    brickHitSound = LoadSound("ball_collision.wav");
    paddleHitSound = LoadSound("ball_collision.wav");
    gameOverSound = LoadSound("ball_collision.wav");

    InitGame();
    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        UpdateDrawFrame();
    }

    UnloadGame();
    CloseAudioDevice();
    CloseWindow();

    return 0;
}

//------------------------------------------------------------------------------------
// Module Functions Definitions (local)
//------------------------------------------------------------------------------------
void InitGame(void)
{
    brickSize = (Vector2){ (screenWidth - (BRICKS_PER_LINE + 1) * BRICK_GAP) / BRICKS_PER_LINE, 30 };

    // Initialize player
    player.position = (Vector2){ screenWidth / 2, screenHeight * 7 / 8 };
    player.life = PLAYER_MAX_LIFE;

    // Adjust paddle size based on difficulty
    if (gameLevel == 1) player.size = (Vector2){ screenWidth / 8, 20 };       // Easy
    else if (gameLevel == 2) player.size = (Vector2){ screenWidth / 10, 20 }; // Intermediate
    else if (gameLevel == 3) player.size = (Vector2){ screenWidth / 12, 20 }; // Hard

    // Initialize ball
    ball.position = (Vector2){ screenWidth / 2, screenHeight * 7 / 8 - 30 };
    ball.radius = 7;
    ball.active = false;

    // Adjust initial ball speed based on difficulty
    if (gameLevel == 1) ball.speed = (Vector2){ 3, -4 };       // Easy
    else if (gameLevel == 2) ball.speed = (Vector2){ 4, -6 };  // Intermediate
    else if (gameLevel == 3) ball.speed = (Vector2){ 5, -8 };  // Hard

    // Initialize bricks
    int initialDownPosition = 50;
    for (int i = 0; i < LINES_OF_BRICKS; i++)
    {
        for (int j = 0; j < BRICKS_PER_LINE; j++)
        {
            brick[i][j].position = (Vector2){
                j * (brickSize.x + BRICK_GAP) + BRICK_GAP,
                i * (brickSize.y + BRICK_GAP) + initialDownPosition
            };
            brick[i][j].active = true;
            brick[i][j].color = brickColors[i % 4];
        }
    }

    if (score > highScore) highScore = score;
    score = 0;
    gameOver = false;
    pause = false;
}

void UpdateGame(void)
{
    if (gameLevel == 0) return; // Do nothing if on the home page

    if (!gameOver)
    {
        if (IsKeyPressed(KEY_P)) pause = !pause;

        if (!pause)
        {
            // Player movement
            if (IsKeyDown(KEY_LEFT)) player.position.x -= 5;
            if ((player.position.x - player.size.x / 2) <= 0) player.position.x = player.size.x / 2;
            if (IsKeyDown(KEY_RIGHT)) player.position.x += 5;
            if ((player.position.x + player.size.x / 2) >= screenWidth) player.position.x = screenWidth - player.size.x / 2;

            // Ball launch
            if (!ball.active && IsKeyPressed(KEY_SPACE)) ball.active = true;

            // Ball movement
            if (ball.active)
            {
                ball.position.x += ball.speed.x;
                ball.position.y += ball.speed.y;

                // Ball collision with walls
                if ((ball.position.x + ball.radius) >= screenWidth || (ball.position.x - ball.radius) <= 0)
                    ball.speed.x *= -1;

                if ((ball.position.y - ball.radius) <= 0)
                    ball.speed.y *= -1;

                // Ball falls below the screen
                if ((ball.position.y + ball.radius) >= screenHeight)
                {
                    ball.active = false;
                    player.life--;

                    if (player.life <= 0)
                    {
                        gameOver = true;
                        PlaySound(gameOverSound);
                    }
                }

                // Ball collision with player
                if (CheckCollisionCircleRec(ball.position, ball.radius,
                    (Rectangle){ player.position.x - player.size.x / 2, player.position.y - player.size.y / 2, player.size.x, player.size.y }))
                {
                    ball.speed.y *= -1;
                    PlaySound(paddleHitSound);
                }

                // Ball collision with bricks
                for (int i = 0; i < LINES_OF_BRICKS; i++)
                {
                    for (int j = 0; j < BRICKS_PER_LINE; j++)
                    {
                        if (brick[i][j].active)
                        {
                            Rectangle brickRect = {
                                brick[i][j].position.x - brickSize.x / 2,
                                brick[i][j].position.y - brickSize.y / 2,
                                brickSize.x,
                                brickSize.y
                            };

                            if (CheckCollisionCircleRec(ball.position, ball.radius, brickRect))
                            {
                                brick[i][j].active = false;
                                ball.speed.y *= -1;
                                score += 10;
                                PlaySound(brickHitSound);
                                break;
                            }
                        }
                    }
                }
            }
            else
            {
                ball.position = (Vector2){ player.position.x, screenHeight * 7 / 8 - 30 };
            }
        }
    }
    else
    {
        if (IsKeyPressed(KEY_ENTER))
        {
            gameLevel = 0; // Go back to home page
            InitGame();
        }
    }
}

void DrawHomePage(void)
{
    BeginDrawing();
    ClearBackground(BLACK);

    DrawText("BRICK BREAKER GAME", screenWidth / 2 - MeasureText("BRICK BREAKER GAME", 40) / 2, 150, 40, RAYWHITE);
    DrawText("SELECT A DIFFICULTY LEVEL", screenWidth / 2 - MeasureText("SELECT A DIFFICULTY LEVEL", 20) / 2, 300, 20, LIGHTGRAY);
    DrawText("[1] EASY", screenWidth / 2 - MeasureText("[1] EASY", 20) / 2, 400, 20, GREEN);
    DrawText("[2] INTERMEDIATE", screenWidth / 2 - MeasureText("[2] INTERMEDIATE", 20) / 2, 450, 20, YELLOW);
    DrawText("[3] HARD", screenWidth / 2 - MeasureText("[3] HARD", 20) / 2, 500, 20, RED);

    EndDrawing();
}

void DrawGame(void)
{
    BeginDrawing();
    ClearBackground(BLACK);

    if (gameLevel == 0)
    {
        DrawHomePage();
        EndDrawing();
        return;
    }

    if (!gameOver)
    {
        // Draw player
        DrawRectangle(player.position.x - player.size.x / 2, player.position.y - player.size.y / 2, player.size.x, player.size.y, WHITE);

        // Draw lives
        for (int i = 0; i < player.life; i++)
        {
            DrawRectangle(20 + i * 30, screenHeight - 40, 20, 20, RED);
        }

        // Draw ball
        DrawCircleV(ball.position, ball.radius, WHITE);

        // Draw bricks
        for (int i = 0; i < LINES_OF_BRICKS; i++)
        {
            for (int j = 0; j < BRICKS_PER_LINE; j++)
            {
                if (brick[i][j].active)
                {
                    DrawRectangle(brick[i][j].position.x, brick[i][j].position.y, brickSize.x, brickSize.y, brick[i][j].color);
                }
            }
        }

        // Draw score
        DrawText(TextFormat("SCORE: %04i", score), 20, 20, 20, WHITE);
        DrawText(TextFormat("HIGHSCORE: %04i", highScore), screenWidth - 200, 20, 20, WHITE);

        if (pause)
            DrawText("GAME PAUSED", screenWidth / 2 - MeasureText("GAME PAUSED", 20) / 2, screenHeight / 2, 20, GRAY);
    }
    else
    {
        DrawText("GAME OVER", screenWidth / 2 - MeasureText("GAME OVER", 40) / 2, screenHeight / 2 - 40, 40, RED);
        DrawText("PRESS [ENTER] TO RETURN TO HOME", screenWidth / 2 - MeasureText("PRESS [ENTER] TO RETURN TO HOME", 20) / 2, screenHeight / 2, 20, RAYWHITE);
    }

    EndDrawing();
}

void UpdateDrawFrame(void)
{
    if (gameLevel == 0) // Home Page
    {
        if (IsKeyPressed(KEY_ONE)) { gameLevel = 1; InitGame(); }       // Easy
        else if (IsKeyPressed(KEY_TWO)) { gameLevel = 2; InitGame(); }  // Intermediate
        else if (IsKeyPressed(KEY_THREE)) { gameLevel = 3; InitGame(); } // Hard

        DrawHomePage();
    }
    else
    {
        UpdateGame();
        DrawGame();
    }
}

void UnloadGame(void)
{
    UnloadSound(brickHitSound);
    UnloadSound(paddleHitSound);
    UnloadSound(gameOverSound);
}
