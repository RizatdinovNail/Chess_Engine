#include <raylib.h>
#include <iostream>
#include "chess/Board.h"
#include "utilities/PieceAssets.h"
#include "game/Game.h"

int main()
{
    const int WIDTH = 1280;
    const int HEIGHT = 750;
    const int FPS = 60;
    const int BOARD_SIZE = 500;
    const int BOARD_OFFSET = BOARD_SIZE / 8 * 2;

    InitWindow(WIDTH, HEIGHT, "Chess Engine");
    SetTargetFPS(FPS);
    Board board = Board();
    Game game = Game(board, BOARD_SIZE, BOARD_OFFSET);
    PieceAssets pieceAssets = PieceAssets();
    pieceAssets.load();
    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(Color{24, 28, 36, 255});
        game.DrawBoard(pieceAssets);
        game.Run();
        game.DrawUI(pieceAssets);
        EndDrawing();
    }
    pieceAssets.unload();
    CloseWindow();
}