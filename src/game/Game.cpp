#include <cmath>
#include <iostream>
#include <raylib.h>
#include <bits/stdc++.h>
#include "game/Game.h"
#include "utilities/PieceAssets.h"
#include "game/PlayerStates.h"
#include "utilities/Timer.h"

Game::Game(Board &board, int boardSize, int boardOffset) : board(board),
                                                           boardSize(boardSize),
                                                           boardOffset(boardOffset)
{
    player1.setState(Play::getInstance());
}

void Game::Run()
{
    if (isGameFinished)
        return;
    HandleInput();

    if (player1.getCurrentState() == &Play::getInstance())
    {
        UpdateTimer(&player1.getPlayerTimer());
    }
    else if (player2.getCurrentState() == &Play::getInstance())
    {
        UpdateTimer(&player2.getPlayerTimer());
    }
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

            if (!board.IsMoveLegal(chosenPiece, chosenPiece->getPosition(), target))
            {
                chosenPiece = nullptr;
                return;
            }

            if (board.MovePiece(chosenPiece->getPosition(), target))
            {
                SwapStates(playerState);
                chosenPiece = nullptr;
                if (CheckWin(player1) && !isGameFinished)
                {
                    std::cout << "Player 1 is won" << std::endl;
                    isGameFinished = true;
                }

                else if (CheckWin(player2) && !isGameFinished)
                {
                    std::cout << "Player 2 is won" << std::endl;
                    isGameFinished = true;
                }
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
        const int tileSize = boardSize / 8;

        for (int i = 0; i < legalMoves.size(); ++i)
        {
            if (!board.isInside(legalMoves[i].x, legalMoves[i].y))
                continue;

            if (board.hasFriendlyPiece(
                    legalMoves[i].x,
                    legalMoves[i].y,
                    chosenPiece->getColor()))
                continue;

            const float centerX =
                boardOffset + (legalMoves[i].x + 0.5f) * tileSize;
            const float centerY =
                boardOffset + (legalMoves[i].y + 0.5f) * tileSize;

            if (board.hasEnemyPiece(
                    legalMoves[i].x,
                    legalMoves[i].y,
                    chosenPiece->getColor()))
            {
                DrawRing(
                    Vector2{centerX, centerY},
                    tileSize * 0.38f,
                    tileSize * 0.46f,
                    0.0f,
                    360.0f,
                    64,
                    Fade(BLACK, 0.35f));
            }
            else
            {
                DrawCircleV(
                    Vector2{centerX, centerY},
                    tileSize * 0.16f,
                    Fade(BLACK, 0.35f));
            }
        }
    }
}

Vector2 Game::MouseToGrid(Vector2 mousePosition)
{
    return Vector2(floor(mousePosition.x / (boardSize / 8)) - 2,
                   floor(mousePosition.y / (boardSize / 8)) - 2);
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
        !board.hasFriendlyPiece(target.x, target.y, player.getPlayerColor()) &&
        board.IsMoveLegal(chosenPiece, chosenPiece->getPosition(), target))
    {
        player.addCapturedPiece(piece->getType());
        board.MovePiece(chosenPiece->getPosition(), target);
        if (CheckWin(player1) && !isGameFinished)
        {
            std::cout << "Player 1 is won" << std::endl;
            isGameFinished = true;
        }

        else if (CheckWin(player2) && !isGameFinished)
        {
            std::cout << "Player 2 is won" << std::endl;
            isGameFinished = true;
        }
        return true;
    }
    return false;
}

void Game::SwapStates(const PlayerState *playerState)
{
    if (playerState == &Play::getInstance())
    {
        player1.setState(Pass::getInstance());
        player1.toggle();
        player2.setState(Play::getInstance());
        StartTimer(&player2.getPlayerTimer(), player2.getCurrentTime());
        player1.UpdateTime(GetPlayerTime(&player1.getPlayerTimer()));
        return;
    }
    else
    {
        player2.setState(Pass::getInstance());
        player2.toggle();
        player1.setState(Play::getInstance());
        StartTimer(&player1.getPlayerTimer(), player1.getCurrentTime());
        player2.UpdateTime(GetPlayerTime(&player2.getPlayerTimer()));
        return;
    }
}

void Game::StartTimer(Timer *timer, float time)
{
    if (timer != NULL)
        timer->Time = time;
}

void Game::UpdateTimer(Timer *timer)
{
    if (timer != NULL && timer->Time > 0)
    {
        timer->Time -= GetFrameTime();
    }
}

float Game::GetPlayerTime(Timer *timer)
{
    if (timer != NULL)
        return timer->Time;
    return 0;
}

bool Game::TimerDone(Timer *timer)
{
    if (timer != NULL)
        return timer->Time <= 0;
    return false;
}

bool Game::CheckWin(Player &player) const
{
    for (int i = 0; i < 8; ++i)
    {
        for (int j = 0; j < 8; ++j)
        {
            const Piece *piece = board.GetPieceAt(i, j);
            if (piece == nullptr)
                continue;
            if (piece->getColor() == player.getPlayerColor())
                continue;
            const std::vector<BoardPosition> legalMoves = piece->GetLegalMoves(board);
            for (int l = 0; l < legalMoves.size(); ++l)
            {
                if (board.IsMoveLegal(piece, piece->getPosition(), legalMoves[l]))
                    return false;
            }
        }
    }

    return true;
}

void Game::DrawUI(const PieceAssets &assets) const
{
    constexpr int clockWidth = 170;
    constexpr int clockHeight = 48;
    constexpr int gap = 12;

    const bool whiteActive =
        player1.getCurrentState() == &Play::getInstance();

    const auto drawClock = [](const char *label, const Timer &timer,
                              bool active, int x, int y)
    {
        const int seconds = timer.Time > 0.0f
                                ? static_cast<int>(timer.Time)
                                : 0;

        const Color background = active
                                     ? Color{70, 95, 125, 255}
                                     : Color{45, 50, 60, 255};

        const Rectangle box = {
            static_cast<float>(x),
            static_cast<float>(y),
            static_cast<float>(clockWidth),
            static_cast<float>(clockHeight)};

        DrawRectangleRounded(box, 0.2f, 8, background);
        DrawText(label, x + 12, y + 15, 18, RAYWHITE);
        DrawText(TextFormat("%02d:%02d", seconds / 60, seconds % 60),
                 x + 82, y + 11, 26, RAYWHITE);
    };

    drawClock("Black", player2.getPlayerTimer(), !whiteActive,
              boardOffset, boardOffset - clockHeight - gap);

    drawClock("White", player1.getPlayerTimer(), whiteActive,
              boardOffset + boardSize - clockWidth,
              boardOffset + boardSize + gap);

    constexpr int iconSize = 26;
    constexpr int iconGap = 4;
    constexpr int columns = 8;

    const auto drawCaptured = [&](const Player &player, PieceColor capturedColor,
                                  int startX, int startY)
    {
        const auto &pieces = player.getCapturedPieces();

        for (std::size_t i = 0; i < pieces.size(); ++i)
        {
            const int index = static_cast<int>(i);
            const int x = startX + (index % columns) * (iconSize + iconGap);
            const int y = startY + (index / columns) * (iconSize + iconGap);

            const Texture2D texture = assets.get(capturedColor, pieces[i]);
            const Rectangle source = {
                0.0f, 0.0f,
                static_cast<float>(texture.width),
                static_cast<float>(texture.height)};
            const Rectangle destination = {
                static_cast<float>(x),
                static_cast<float>(y),
                static_cast<float>(iconSize),
                static_cast<float>(iconSize)};

            DrawTexturePro(texture, source, destination, Vector2{0, 0},
                           0.0f, WHITE);
        }
    };

    const int blackBarY = boardOffset - clockHeight - gap;
    const int whiteBarY = boardOffset + boardSize + gap;

    drawCaptured(player2, PieceColor::White,
                 boardOffset + clockWidth + gap, blackBarY);
    drawCaptured(player1, PieceColor::Black,
                 boardOffset, whiteBarY);
}