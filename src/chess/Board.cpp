#include <iostream>
#include "chess/Board.h"
#include <algorithm>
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

Piece *Board::GetPieceAt(int file, int rank) const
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

std::string Board::PositionToChess(const BoardPosition &position) const
{
    constexpr std::array<char, 8> files{'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h'};

    if (position.x < 0 || position.x >= 8 || position.y < 0 || position.y >= 8)
    {
        return {};
    }

    char file = files[position.x];
    char rank = static_cast<char>('8' - position.y);
    return {file, rank};
}

void Board::AddToMoveHistory(BoardPosition from, BoardPosition to, PieceType type, PieceColor color)
{
    const bool isCapture = (GetPieceAt(to.x, to.y) != nullptr && GetPieceAt(to.x, to.y)->getColor() != color);

    PieceColor enemyColor = (color == PieceColor::White) ? PieceColor::Black : PieceColor::White;
    const bool inCheck = IsKingUnderCheck(enemyColor);
    const bool isCheckmate = inCheck && !hasPossibleMoves(enemyColor);

    std::string notation = PositionToChess(to);
    if (isCapture)
        notation += "x";
    if (isCheckmate)
        notation += "#";
    else if (inCheck)
        notation += "+";

    moveHistory.push_back(MoveEntry{notation, type, color});
}
std::vector<MoveEntry> Board::getMoveHistory() const
{
    return moveHistory;
}

bool Board::IsKingUnderCheck(PieceColor kingColor)
{
    BoardPosition kingPosition(-1, -1);

    for (int y = 0; y < 8; ++y)
    {
        for (int x = 0; x < 8; ++x)
        {
            const Piece *piece = GetPieceAt(x, y);
            if (piece != nullptr &&
                piece->getColor() == kingColor &&
                piece->getType() == PieceType::King)
            {
                kingPosition = piece->getPosition();
                break;
            }
        }
    }

    if (!isInside(kingPosition.x, kingPosition.y))
    {
        return false;
    }

    for (int y = 0; y < 8; ++y)
    {
        for (int x = 0; x < 8; ++x)
        {
            const Piece *piece = GetPieceAt(x, y);
            if (piece == nullptr || piece->getColor() == kingColor)
            {
                continue;
            }
            for (const BoardPosition &move : piece->GetLegalMoves(*this))
            {
                if (move.x == kingPosition.x && move.y == kingPosition.y)
                {
                    return true;
                }
            }
        }
    }

    return false;
}

bool Board::IsMoveLegal(const Piece *chosenPiece, BoardPosition from, BoardPosition to)
{
    if (chosenPiece == nullptr)
    {
        return false;
    }

    const std::vector<BoardPosition> legalMoves = chosenPiece->GetLegalMoves(*this);
    const bool isCandidateMove = std::any_of(
        legalMoves.begin(),
        legalMoves.end(),
        [to](const BoardPosition &move)
        { return move.x == to.x && move.y == to.y; });

    if (!isCandidateMove)
    {
        return false;
    }

    struct MoveGuard
    {
        Board &board;
        BoardPosition from;
        BoardPosition to;
        std::unique_ptr<Piece> savedCaptured;

        ~MoveGuard()
        {
            board.MovePiece(to, from);
            if (savedCaptured)
            {
                savedCaptured->Move(to.x, to.y);
                board.squares[to.x][to.y] = std::move(savedCaptured);
            }
        }
    };

    std::unique_ptr<Piece> captured = std::move(squares[to.x][to.y]);
    MoveGuard guard{*this, from, to, std::move(captured)};

    MovePiece(from, to);
    return !IsKingUnderCheck(chosenPiece->getColor());
}

bool Board::hasInsufficientMaterial(PieceColor color) const
{
    int knights = 0;
    int bishops = 0;

    for (int row = 0; row < 8; ++row)
    {
        for (int col = 0; col < 8; ++col)
        {
            const Piece *piece = GetPieceAt(row, col);
            if (piece == nullptr || piece->getColor() != color)
            {
                continue;
            }

            switch (piece->getType())
            {
            case PieceType::Pawn:
            case PieceType::Rook:
            case PieceType::Queen:
                return false;
            case PieceType::Knight:
                ++knights;
                break;
            case PieceType::Bishop:
                ++bishops;
                break;
            case PieceType::King:
                break;
            }
        }
    }
    return (knights + bishops) <= 1;
}

bool Board::hasPossibleMoves(PieceColor color)
{
    for (int i = 0; i < 8; ++i)
    {
        for (int y = 0; y < 8; ++y)
        {
            if (isEmpty(i, y))
                continue;
            const Piece *piece = GetPieceAt(i, y);
            if (piece->getColor() != color)
                continue;
            const std::vector<BoardPosition> legalMoves = piece->GetLegalMoves(*this);
            for (int m = 0; m < legalMoves.size(); ++m)
            {
                if (IsMoveLegal(piece, piece->getPosition(), legalMoves[m]))
                    return true;
            }
        }
    }

    return false;
}
