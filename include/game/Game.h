#pragma once
#include "chess/Board.h"
#include "game/Player.h"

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

    Player player1 = Player1(PieceColor::White);
    Player player2 = Player1(PieceColor::Black);

    // FUNCTIONS
    void HandleInput();
    Vector2 MouseToGrid(Vector2);
    bool isLegal(BoardPosition &) const;
    bool ChoosePiece(Player &, Piece *, BoardPosition &);
    void CapturePiece(Player &, Piece *, BoardPosition &);
    void SwapStates(const PlayerState *);
};