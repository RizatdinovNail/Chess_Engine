#include <iostream>
#include "chess/Board.h"

Board::Board()
{
    for (int i = 0; i < 8; ++i)
    {
        squares[i][1] = std::make_unique<Pawn>(PieceColor::Black, PieceType::Pawn, BoardPosition(i, 1), 1);
        squares[i][6] = std::make_unique<Pawn>(PieceColor::White, PieceType::Pawn, BoardPosition(i, 6), 6);
    }

    squares[0][0] = std::make_unique<Rook>(PieceColor::Black, PieceType::Rook, BoardPosition(0, 0));
    squares[0][7] = std::make_unique<Rook>(PieceColor::White, PieceType::Rook, BoardPosition(0, 7));
    squares[7][0] = std::make_unique<Rook>(PieceColor::Black, PieceType::Rook, BoardPosition(7, 0));
    squares[7][7] = std::make_unique<Rook>(PieceColor::White, PieceType::Rook, BoardPosition(7, 7));

    squares[1][0] = std::make_unique<Knight>(PieceColor::Black, PieceType::Knight, BoardPosition(1, 0));
    squares[1][7] = std::make_unique<Knight>(PieceColor::White, PieceType::Knight, BoardPosition(1, 7));
    squares[6][0] = std::make_unique<Knight>(PieceColor::Black, PieceType::Knight, BoardPosition(6, 0));
    squares[6][7] = std::make_unique<Knight>(PieceColor::White, PieceType::Knight, BoardPosition(6, 7));

    squares[2][0] = std::make_unique<Bishop>(PieceColor::Black, PieceType::Bishop, BoardPosition(2, 0));
    squares[2][7] = std::make_unique<Bishop>(PieceColor::White, PieceType::Bishop, BoardPosition(2, 7));
    squares[5][0] = std::make_unique<Bishop>(PieceColor::Black, PieceType::Bishop, BoardPosition(5, 0));
    squares[5][7] = std::make_unique<Bishop>(PieceColor::White, PieceType::Bishop, BoardPosition(5, 7));

    squares[3][0] = std::make_unique<Queen>(PieceColor::Black, PieceType::Queen, BoardPosition(3, 0));
    squares[3][7] = std::make_unique<Queen>(PieceColor::White, PieceType::Queen, BoardPosition(3, 7));
    squares[4][0] = std::make_unique<King>(PieceColor::Black, PieceType::King, BoardPosition(4, 0));
    squares[4][7] = std::make_unique<King>(PieceColor::White, PieceType::King, BoardPosition(4, 7));
}

const Piece *Board::GetPieceAt(int file, int rank) const
{
    if (!isInside(file, rank))
    {
        return nullptr;
    }
    return squares[file][rank].get();
}

bool Board::isInside(int x, int y) const
{
    return x >= 0 && x < 8 && y >= 0 && y < 8;
}

bool Board::isEmpty(int x, int y) const
{
    return isInside(x, y) && GetPieceAt(x, y) == nullptr;
}

bool Board::hasEnemyPiece(int x, int y, PieceColor pieceColor) const
{
    const Piece *piece = GetPieceAt(x, y);
    return piece != nullptr && piece->getColor() != pieceColor;
}

bool Board::hasFriendlyPiece(int x, int y, PieceColor pieceColor) const
{

    const Piece *piece = GetPieceAt(x, y);
    return piece != nullptr && piece->getColor() == pieceColor;
}

bool Board::MovePiece(BoardPosition from, BoardPosition to)
{
    auto movingPiece = std::move(squares[from.x][from.y]);
    movingPiece->Move(to.x, to.y);
    squares[to.x][to.y] = std::move(movingPiece);
    return true;
}