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

private:
    int boardSize;
    std::array<std::array<std::unique_ptr<Piece>, 8>, 8> squares{};

    // FUNCTIONS
};
