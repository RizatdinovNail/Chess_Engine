#include <cmath>
#include <iostream>
#include <raylib.h>
#include <bits/stdc++.h>
#include "game/Game.h"
#include "utilities/PieceAssets.h"
#include "game/PlayerStates.h"

Game::Game(Board &board, int boardSize, int boardOffset) : board(board),
                                                           boardSize(boardSize),
                                                           boardOffset(boardOffset)
{
    player1.setState(Play::getInstance());
}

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
        Piece *piece = board.GetPieceAt(mousePosition.x, mousePosition.y);
        const PlayerState *playerState = player1.getCurrentState();
        BoardPosition target{
            static_cast<int>(mousePosition.x),
            static_cast<int>(mousePosition.y)};
        if ((piece == nullptr || !board.hasFriendlyPiece(mousePosition.x, mousePosition.y, piece->getColor())) &&
            chosenPiece != nullptr &&
            board.isInside(mousePosition.x, mousePosition.y))
        {

            if (!isLegal(target))
            {
                chosenPiece = nullptr;
                return;
            }

            if (board.MovePiece(chosenPiece->getPosition(), target))
            {
                SwapStates(playerState);
                chosenPiece = nullptr;
                return;
            }
        }
        if (playerState == &Play::getInstance())
        {
            if (ChoosePiece(player1, piece, target))
                return;
            if (CapturePiece(player1, piece, target))
            {
                SwapStates(playerState);
                chosenPiece = nullptr;
                return;
            }
        }
        else
        {
            if (ChoosePiece(player2, piece, target))
                return;
            if (CapturePiece(player2, piece, target))
            {
                SwapStates(playerState);
                chosenPiece = nullptr;
                return;
            }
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
            if (piece != nullptr && !piece->isCaptured())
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

bool Game::isLegal(BoardPosition &target) const
{
    const std::vector<BoardPosition> legalMoves = chosenPiece->GetLegalMoves(board);

    for (auto i : legalMoves)
    {
        if (i.x == target.x && i.y == target.y)
        {
            return true;
        }
    }
    return false;
}

bool Game::ChoosePiece(Player &player, Piece *piece, BoardPosition &target)
{
    if (piece != nullptr &&
        board.hasFriendlyPiece(target.x, target.y, player.getPlayerColor()))
    {
        chosenPiece = piece;
        return true;
    }
    return false;
}

bool Game::CapturePiece(Player &player, Piece *piece, BoardPosition &target)
{
    if (piece != nullptr &&
        chosenPiece != nullptr &&
        !board.hasFriendlyPiece(target.x, target.y, player.getPlayerColor()) && isLegal(target))
    {
        piece->setCapturedState();
        board.MovePiece(chosenPiece->getPosition(), target);
        return true;
    }
    return false;
}

void Game::SwapStates(const PlayerState *playerState)
{
    std::cout << (int)(playerState == &Play::getInstance()) << std::endl;
    if (playerState == &Play::getInstance())
    {
        player1.setState(Pass::getInstance());
        player1.toggle();
        player2.setState(Play::getInstance());
        return;
    }
    else
    {
        player2.setState(Pass::getInstance());
        player2.toggle();
        player1.setState(Play::getInstance());
        return;
    }
}