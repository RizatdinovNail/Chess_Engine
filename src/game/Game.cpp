#include <cmath>
#include <iostream>
#include <raylib.h>
#include <bits/stdc++.h>
#include "game/Game.h"
#include "utilities/PieceAssets.h"

Game::Game(Board &board, int boardSize, int boardOffset) : board(board), boardSize(boardSize), boardOffset(boardOffset) {}

void Game::Run()
{
    HandleInput();
}

void Game::HandleInput()
{
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        Vector2 mousePosition = MouseToGrid(GetMousePosition());
        if (!board.isInside(mousePosition.x, mousePosition.y))
        {
            chosenPiece = nullptr;
            return;
        }
        const Piece *piece = board.GetPieceAt(mousePosition.x, mousePosition.y);
        if ((piece == nullptr || !board.hasFriendlyPiece(mousePosition.x, mousePosition.y, piece->getColor())) &&
            chosenPiece != nullptr &&
            board.isInside(mousePosition.x, mousePosition.y))
        {
            BoardPosition target{
                static_cast<int>(mousePosition.x),
                static_cast<int>(mousePosition.y)};
            const std::vector<BoardPosition> legalMoves = chosenPiece->GetLegalMoves(board);
            bool isLegal = false;

            for (auto i : legalMoves)
            {
                if (i.x == target.x && i.y == target.y)
                {
                    isLegal = true;
                    break;
                }
            }

            if (isLegal == false)
                return;

            if (board.MovePiece(chosenPiece->getPosition(), target))
                chosenPiece = nullptr;
        }
        else if (piece != nullptr && board.hasFriendlyPiece(mousePosition.x, mousePosition.y, piece->getColor()))
        {
            chosenPiece = piece;
        }
    }
}

void Game::DrawBoard(const PieceAssets &assets) const
{
    for (int i = 0; i < 8; ++i)
    {
        for (int j = 0; j < 8; ++j)
        {
            DrawRectangle(boardOffset + i * boardSize / 8,
                          boardOffset + j * boardSize / 8,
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
            const Piece *piece = board.GetPieceAt(i, j);
            if (piece != nullptr)
            {
                PieceType type = piece->getType();
                PieceColor color = piece->getColor();

                DrawTextureEx(assets.get(color, type),
                              Vector2(boardOffset + i * boardSize / 8,
                                      boardOffset + j * boardSize / 8),
                              0.0f,
                              0.4f,
                              WHITE);
                SetTextureFilter(assets.get(color, type), TEXTURE_FILTER_BILINEAR);
            }
        }
    }

    if (chosenPiece != nullptr)
    {
        const std::vector<BoardPosition> legalMoves = chosenPiece->GetLegalMoves(board);
        for (int i = 0; i < legalMoves.size(); ++i)
        {
            if (board.isInside(legalMoves[i].x, legalMoves[i].y) &&
                !board.hasFriendlyPiece(legalMoves[i].x, legalMoves[i].y, chosenPiece->getColor()))
                DrawRectangle(boardOffset + legalMoves[i].x * boardSize / 8,
                              boardOffset + legalMoves[i].y * boardSize / 8,
                              boardSize / 8 + 1,
                              boardSize / 8 + 1,
                              Color(0, 0, 0, 100));
        }
    }
}

Vector2 Game::MouseToGrid(Vector2 mousePosition)
{
    return Vector2(floor(mousePosition.x / (boardSize / 8)) - 2,
                   floor(mousePosition.y / (boardSize / 8)) - 2);
}