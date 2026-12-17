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

    Font font = LoadFont("assets/Font/Roboto.ttf");
    Board board = Board();
    Game game = Game(board, BOARD_SIZE, BOARD_OFFSET);
    PieceAssets pieceAssets = PieceAssets();
    pieceAssets.load();

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(Color{0, 0, 0, 255});
        game.DrawBoard(pieceAssets, font);
        game.Run();
        game.DrawUI(pieceAssets, font);
        EndDrawing();
    }
    pieceAssets.unload();
    CloseWindow();
}