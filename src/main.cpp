#include <raylib.h>

int main()
{
    const int WIDTH = 1280;
    const int HEIGHT = 720;
    const int FPS = 60;

    InitWindow(WIDTH, HEIGHT, "Chess Engine");
    SetTargetFPS(FPS);

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(Color{24, 28, 36, 255});
        EndDrawing();
    }

    CloseWindow();
    return 0;
}