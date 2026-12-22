#include "raylib.h"

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 450

typedef struct Ball {
    Vector2 position;
    Vector2 velocity;
    float radius;
    Color color;
} Ball;

static void ResetBall(Ball *ball)
{
    ball->position = (Vector2){ SCREEN_WIDTH / 2.0f, SCREEN_HEIGHT / 2.0f };
    ball->velocity = (Vector2){ 220.0f, 170.0f };
    ball->radius = 22.0f;
    ball->color = (Color){ 0, 190, 255, 255 };
}

int main(void)
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "raylib on GitHub Pages");
    SetTargetFPS(60);

    Ball ball;
    ResetBall(&ball);

    int score = 0;

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();

        // 鼠标/触摸移动挡板,键盘左右移动
        float paddleX = (float)GetMouseX();
        if (IsKeyDown(KEY_LEFT)) paddleX -= 320.0f * dt;
        if (IsKeyDown(KEY_RIGHT)) paddleX += 320.0f * dt;
        if (paddleX < 60.0f) paddleX = 60.0f;
        if (paddleX > SCREEN_WIDTH - 60.0f) paddleX = SCREEN_WIDTH - 60.0f;

        ball.position.x += ball.velocity.x * dt;
        ball.position.y += ball.velocity.y * dt;

        if (ball.position.x <= ball.radius || ball.position.x >= SCREEN_WIDTH - ball.radius)
            ball.velocity.x *= -1.0f;

        if (ball.position.y <= ball.radius)
            ball.velocity.y *= -1.0f;

        // 挡板碰撞(屏幕底部)
        Rectangle paddle = { paddleX - 60.0f, SCREEN_HEIGHT - 40.0f, 120.0f, 14.0f };
        if (ball.velocity.y > 0 &&
            CheckCollisionCircleRec(ball.position, ball.radius, paddle))
        {
            ball.velocity.y *= -1.0f;
            ball.velocity.x += (ball.position.x - paddleX) * 2.0f;
            score++;
        }

        if (ball.position.y >= SCREEN_HEIGHT + ball.radius)
        {
            score = 0;
            ResetBall(&ball);
        }

        BeginDrawing();
            ClearBackground((Color){ 18, 22, 38, 255 });

            DrawText("raylib Web Demo", 20, 18, 22, RAYWHITE);
            DrawText("MOVE: mouse or <- / ->   SCORE:", 20, 48, 14, (Color){ 160, 170, 200, 255 });
            DrawText(TextFormat("%d", score), 268, 48, 14, (Color){ 0, 220, 140, 255 });

            DrawCircleV(ball.position, ball.radius, ball.color);
            DrawRectangleRec(paddle, (Color){ 0, 220, 140, 255 });

            DrawText("Built with raylib + Emscripten, deployed via GitHub Pages",
                     20, SCREEN_HEIGHT - 24, 12, (Color){ 110, 120, 150, 255 });
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
