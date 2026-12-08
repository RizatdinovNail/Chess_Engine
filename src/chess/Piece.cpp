#include "chess/Piece.h"
#include "chess/Board.h"

std::vector<BoardPosition> Pawn::GetLegalMoves(const Board &board) const
{
    const int dir = (color == PieceColor::Black) ? 1 : -1;
    std::vector<BoardPosition> moves;

    BoardPosition oneStep{position.x, position.y + dir};
    if (board.isInside(oneStep.x, oneStep.y) && board.isEmpty(oneStep.x, oneStep.y))
    {
        moves.push_back(oneStep);

        BoardPosition twoStep{position.x, position.y + 2 * dir};
        if (position.y == startY && board.isInside(twoStep.x, twoStep.y) && board.isEmpty(twoStep.x, twoStep.y))
        {
            moves.push_back(twoStep);
        }
    }

    for (int dx : {-1, 1})
    {
        BoardPosition capture{position.x + dx, position.y + dir};
        if (board.isInside(capture.x, capture.y) && board.hasEnemyPiece(capture.x, capture.y, color))
        {
            moves.push_back(capture);
        }
    }

    return moves;
}

std::vector<BoardPosition> Knight::GetLegalMoves(const Board &board) const
{
    static constexpr int offsets[8][2] = {
        {1, 2}, {2, 1}, {2, -1}, {1, -2}, {-1, -2}, {-2, -1}, {-2, 1}, {-1, 2}};

    std::vector<BoardPosition> moves;
    moves.reserve(8);

    for (const auto &[dx, dy] : offsets)
    {
        BoardPosition target{position.x + dx, position.y + dy};
        if (board.isInside(target.x, target.y) && !board.hasFriendlyPiece(target.x, target.y, color))
        {
            moves.push_back(target);
        }
    }
    return moves;
}

std::vector<BoardPosition> Bishop::GetLegalMoves(const Board &board) const
{
    static constexpr std::array<std::pair<int, int>, 4> directions{{
        {1, 1},
        {1, -1},
        {-1, 1},
        {-1, -1},
    }};

    std::vector<BoardPosition> moves;
    moves.reserve(13);

    for (const auto &[dx, dy] : directions)
    {
        for (int step = 1; step < 8; ++step)
        {
            BoardPosition target{position.x + dx * step, position.y + dy * step};

            if (!board.isInside(target.x, target.y))
            {
                break;
            }

            if (board.hasFriendlyPiece(target.x, target.y, color))
            {
                break;
            }

            moves.push_back(target);

            if (board.hasEnemyPiece(target.x, target.y, color))
            {
                break;
            }
        }
    }
    return moves;
}

std::vector<BoardPosition> Rook::GetLegalMoves(const Board &board) const
{
    static constexpr std::array<std::pair<int, int>, 4> directions{{
        {1, 0},
        {0, 1},
        {-1, 0},
        {0, -1},
    }};

    std::vector<BoardPosition> moves;
    moves.reserve(14);

    for (const auto &[dx, dy] : directions)
    {
        for (int step = 1; step < 8; ++step)
        {
            BoardPosition target{position.x + dx * step, position.y + dy * step};

            if (!board.isInside(target.x, target.y))
            {
                break;
            }

            if (board.hasFriendlyPiece(target.x, target.y, color))
            {
                break;
            }

            moves.push_back(target);

            if (board.hasEnemyPiece(target.x, target.y, color))
            {
                break;
            }
        }
    }

    return moves;
}

std::vector<BoardPosition> Queen::GetLegalMoves(const Board &board) const
{
    static constexpr std::array<std::pair<int, int>, 8> directions{{
        {1, 0},
        {0, 1},
        {-1, 0},
        {0, -1},
        {1, 1},
        {1, -1},
        {-1, 1},
        {-1, -1},
    }};

    std::vector<BoardPosition> moves;
    moves.reserve(27);

    for (const auto &[dx, dy] : directions)
    {
        for (int step = 1; step < 8; ++step)
        {
            BoardPosition target{position.x + dx * step, position.y + dy * step};

            if (!board.isInside(target.x, target.y))
            {
                break;
            }

            if (board.hasFriendlyPiece(target.x, target.y, color))
            {
                break;
            }

            moves.push_back(target);

            if (board.hasEnemyPiece(target.x, target.y, color))
            {
                break;
            }
        }
    }

    return moves;
}

std::vector<BoardPosition> King::GetLegalMoves(const Board &board) const
{
    static constexpr std::array<std::pair<int, int>, 8> directions{{
        {1, 0},
        {0, 1},
        {-1, 0},
        {0, -1},
        {1, 1},
        {1, -1},
        {-1, 1},
        {-1, -1},
    }};

    std::vector<BoardPosition> moves;
    moves.reserve(8);

    for (const auto &[dx, dy] : directions)
    {
        BoardPosition target{position.x + dx, position.y + dy};

        if (!board.isInside(target.x, target.y))
        {
            continue;
        }

        if (board.hasFriendlyPiece(target.x, target.y, color))
        {
            continue;
        }

        moves.push_back(target);
    }

    return moves;
}