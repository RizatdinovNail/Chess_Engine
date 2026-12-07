#include <iostream>
#include <raylib.h>
#include "chess/Board.h"
#include "utilites/PieceAssets.h"

Board::Board(int boardSize) : boardSize(boardSize)
{
    for (int i = 0; i < 8; ++i)
    {
        squares[i][1] = std::make_unique<Pawn>(PieceColor::Black, PieceType::Pawn);
        squares[i][6] = std::make_unique<Pawn>(PieceColor::White, PieceType::Pawn);
    }

    squares[0][0] = std::make_unique<Rook>(PieceColor::Black, PieceType::Rook);
    squares[0][7] = std::make_unique<Rook>(PieceColor::White, PieceType::Rook);
    squares[7][0] = std::make_unique<Rook>(PieceColor::Black, PieceType::Rook);
    squares[7][7] = std::make_unique<Rook>(PieceColor::White, PieceType::Rook);

    squares[1][0] = std::make_unique<Knight>(PieceColor::Black, PieceType::Knight);
    squares[1][7] = std::make_unique<Knight>(PieceColor::White, PieceType::Knight);
    squares[6][0] = std::make_unique<Knight>(PieceColor::Black, PieceType::Knight);
    squares[6][7] = std::make_unique<Knight>(PieceColor::White, PieceType::Knight);

    squares[2][0] = std::make_unique<Bishop>(PieceColor::Black, PieceType::Bishop);
    squares[2][7] = std::make_unique<Bishop>(PieceColor::White, PieceType::Bishop);
    squares[5][0] = std::make_unique<Bishop>(PieceColor::Black, PieceType::Bishop);
    squares[5][7] = std::make_unique<Bishop>(PieceColor::White, PieceType::Bishop);

    squares[3][0] = std::make_unique<Queen>(PieceColor::Black, PieceType::Queen);
    squares[3][7] = std::make_unique<Queen>(PieceColor::White, PieceType::Queen);
    squares[4][0] = std::make_unique<King>(PieceColor::Black, PieceType::King);
    squares[4][7] = std::make_unique<King>(PieceColor::White, PieceType::King);
}

void Board::DrawBoard(const PieceAssets &assets, int gridOffset) const
{
    for (int i = 0; i < 8; ++i)
    {
        for (int j = 0; j < 8; ++j)
        {
            DrawRectangle(gridOffset + i * boardSize / 8,
                          gridOffset + j * boardSize / 8,
                          boardSize / 8 + 1,
                          boardSize / 8 + 1,
                          (i + j) % 2 == 0
                              ? Color(186, 202, 68, 255)
                              : Color(118, 150, 86, 255));
        }
    }
    for (int i = 0; i < 8; ++i)
    {
        for (int j = 0; j < 8; ++j)
        {
            Piece *piece = squares[static_cast<int>(i)][static_cast<int>(j)].get();
            if (piece != nullptr)
            {
                PieceType type = piece->getType();
                PieceColor color = piece->getColor();

                DrawTextureEx(assets.get(color, type),
                              Vector2(gridOffset + i * boardSize / 8,
                                      gridOffset + j * boardSize / 8),
                              0.0f,
                              0.4f,
                              WHITE);
                SetTextureFilter(assets.get(color, type), TEXTURE_FILTER_BILINEAR);
            }
        }
    }
}