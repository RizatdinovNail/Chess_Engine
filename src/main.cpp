#include <raylib.h>
#include <iostream>
#include "chess/Board.h"
#include "utilities/PieceAssets.h"

int main()
{
    const int WIDTH = 1280;
    const int HEIGHT = 750;
    const int FPS = 60;
    const int BOARD_SIZE = 500;

    InitWindow(WIDTH, HEIGHT, "Chess Engine");
    SetTargetFPS(FPS);
    Board board = Board(BOARD_SIZE);
    PieceAssets pieceAssets = PieceAssets();
    pieceAssets.load();
    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(Color{24, 28, 36, 255});
        board.DrawBoard(pieceAssets, BOARD_SIZE / 8 * 2);
        board.HandleInput();

        EndDrawing();
    }
    pieceAssets.unload();
    CloseWindow();
}