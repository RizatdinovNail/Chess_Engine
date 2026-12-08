#pragma once
#include "chess/Piece.h"
#include <array>
#include <memory>

struct PieceAssets;

struct BoardPosition;

class Board
{
public:
    Board();
    ~Board() = default;
    bool isInside(int, int) const;
    bool isEmpty(int, int) const;
    bool hasEnemyPiece(int, int, PieceColor) const;
    bool hasFriendlyPiece(int, int, PieceColor) const;
    bool MovePiece(BoardPosition from, BoardPosition to);
    const Piece *GetPieceAt(int file, int rank) const;

private:
    std::array<std::array<std::unique_ptr<Piece>, 8>, 8> squares{};
    Piece *chosenPiece = nullptr;
    Piece *previousPiece = nullptr;
};
