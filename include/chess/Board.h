#pragma once
#include "chess/Piece.h"
#include <array>
#include <memory>

struct PieceAssets;

class Board
{
public:
    Board(int);
    ~Board() = default;
    void DrawBoard(const PieceAssets &, int) const;
    void ChoosePiece(Vector2);
    void HandleInput();

private:
    int boardSize;
    int gridOffset;
    std::array<std::array<std::unique_ptr<Piece>, 8>, 8> squares{};
    Piece *chosenPiece = nullptr;
    Piece *previousPiece = nullptr;
    // FUNCTIONS
    Vector2 MouseToGrid(Vector2 &) const;
};
