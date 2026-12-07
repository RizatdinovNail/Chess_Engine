#include <iostream>
#include <cmath>
#include <raylib.h>
#include "chess/Board.h"
#include "utilities/PieceAssets.h"

Board::Board(int boardSize) : boardSize(boardSize)
{
    for (int i = 0; i < 8; ++i)
    {
        squares[i][1] = std::make_unique<Pawn>(PieceColor::Black, PieceType::Pawn, Vector2(i, 1));
        squares[i][6] = std::make_unique<Pawn>(PieceColor::White, PieceType::Pawn, Vector2(i, 6));
    }

    squares[0][0] = std::make_unique<Rook>(PieceColor::Black, PieceType::Rook, Vector2(0, 0));
    squares[0][7] = std::make_unique<Rook>(PieceColor::White, PieceType::Rook, Vector2(0, 7));
    squares[7][0] = std::make_unique<Rook>(PieceColor::Black, PieceType::Rook, Vector2(7, 0));
    squares[7][7] = std::make_unique<Rook>(PieceColor::White, PieceType::Rook, Vector2(7, 7));

    squares[1][0] = std::make_unique<Knight>(PieceColor::Black, PieceType::Knight, Vector2(1, 0));
    squares[1][7] = std::make_unique<Knight>(PieceColor::White, PieceType::Knight, Vector2(1, 7));
    squares[6][0] = std::make_unique<Knight>(PieceColor::Black, PieceType::Knight, Vector2(6, 0));
    squares[6][7] = std::make_unique<Knight>(PieceColor::White, PieceType::Knight, Vector2(6, 7));

    squares[2][0] = std::make_unique<Bishop>(PieceColor::Black, PieceType::Bishop, Vector2(2, 0));
    squares[2][7] = std::make_unique<Bishop>(PieceColor::White, PieceType::Bishop, Vector2(2, 7));
    squares[5][0] = std::make_unique<Bishop>(PieceColor::Black, PieceType::Bishop, Vector2(5, 0));
    squares[5][7] = std::make_unique<Bishop>(PieceColor::White, PieceType::Bishop, Vector2(5, 7));

    squares[3][0] = std::make_unique<Queen>(PieceColor::Black, PieceType::Queen, Vector2(3, 0));
    squares[3][7] = std::make_unique<Queen>(PieceColor::White, PieceType::Queen, Vector2(3, 7));
    squares[4][0] = std::make_unique<King>(PieceColor::Black, PieceType::King, Vector2(4, 0));
    squares[4][7] = std::make_unique<King>(PieceColor::White, PieceType::King, Vector2(4, 7));
}

void Board::HandleInput()
{
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        ChoosePiece(GetMousePosition());
    }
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

    if (chosenPiece != nullptr)
    {
        std::vector<Vector2> legalMoves = chosenPiece->GetLegalMoves();
        for (int i = 0; i < legalMoves.size(); ++i)
        {
            int x = legalMoves[i].x;
            int y = legalMoves[i].y;
            DrawRectangle(gridOffset + x * boardSize / 8,
                          gridOffset + y * boardSize / 8,
                          boardSize / 8 + 1,
                          boardSize / 8 + 1,
                          Color(0, 0, 0, 100));
        }
    }
}

void Board::ChoosePiece(Vector2 mousePosition)
{
    if (chosenPiece != nullptr)
        previousPiece = chosenPiece;
    Vector2 mouseToGrid = MouseToGrid(mousePosition);
    chosenPiece = squares[static_cast<int>(mouseToGrid.x)][static_cast<int>(mouseToGrid.y)].get();
    if (chosenPiece == nullptr)
    {
        if (previousPiece != nullptr)
        {
            int oldX = static_cast<int>(previousPiece->getPosition().x);
            int oldY = static_cast<int>(previousPiece->getPosition().y);

            std::unique_ptr<Piece> movingPiece = std::move(squares[oldX][oldY]);
            movingPiece->Move(mouseToGrid);

            int newX = static_cast<int>(movingPiece->getPosition().x);
            int newY = static_cast<int>(movingPiece->getPosition().y);
            squares[newX][newY] = std::move(movingPiece);

            previousPiece = nullptr;
            return;
        }
        std::cout << "There is no piece on this square" << std::endl;
        return;
    }
    previousPiece = chosenPiece;
}

Vector2 Board::MouseToGrid(Vector2 &mousePosition) const
{
    return Vector2(floor(mousePosition.x / (boardSize / 8)) - 2,
                   floor(mousePosition.y / (boardSize / 8)) - 2);
}