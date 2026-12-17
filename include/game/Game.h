#pragma once
#include "chess/Board.h"
#include "game/Player.h"

struct PieceAssets;

struct BoardPosition;

enum GameConditions
{
    DRAW,
    WHITEWINS,
    BLACKWINS,
    NONE
};

class Game
{
public:
    Game(Board &, int, int);
    virtual ~Game() = default;
    void Run();
    void DrawBoard(const PieceAssets &, const Font &) const;
    void DrawUI(const PieceAssets &assets, const Font &font) const;

private:
    Board &board;
    int boardSize;
    int boardOffset;
    const Piece *chosenPiece = nullptr;
    GameConditions isGameFinished = GameConditions::NONE;

    Player player1 = Player1(PieceColor::White);
    Player player2 = Player1(PieceColor::Black);

    // FUNCTIONS
    void HandleInput();
    Vector2 MouseToGrid(Vector2);
    bool ChoosePiece(Player &, Piece *, BoardPosition &);
    bool CapturePiece(Player &, Piece *, BoardPosition &);
    void SwapStates(const PlayerState *);
    void StartTimer(Timer *, float);
    void UpdateTimer(Timer *);
    bool TimerDone(Timer *);
    float GetPlayerTime(Timer *);

    bool isDraw();
};