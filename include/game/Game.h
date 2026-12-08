#pragma once
#include "chess/Board.h"

struct PieceAssets;

struct BoardPosition;

class Game
{
public:
    Game(Board &, int, int);
    virtual ~Game() = default;
    void Run();
    void DrawBoard(const PieceAssets &) const;

private:
    Board &board;
    int boardSize;
    int boardOffset;
    const Piece *chosenPiece = nullptr;

    // FUNCTIONS
    void HandleInput();
    Vector2 MouseToGrid(Vector2);
};