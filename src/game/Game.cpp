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
    if (isGameFinished != GameConditions::NONE)
        return;
    HandleInput();

    if (player1.getCurrentState() == &Play::getInstance())
    {
        UpdateTimer(&player1.getPlayerTimer());
        if (TimerDone(&player1.getPlayerTimer()))
        {
            if (!isDraw())
                isGameFinished = GameConditions::BLACKWINS;
        }
    }
    else if (player2.getCurrentState() == &Play::getInstance())
    {
        UpdateTimer(&player2.getPlayerTimer());
        if (TimerDone(&player2.getPlayerTimer()))
        {
            if (!isDraw())
                isGameFinished = GameConditions::WHITEWINS;
        }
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
                board.AddToMoveHistory(chosenPiece->getPosition(), target, chosenPiece->getType(), chosenPiece->getColor());
                SwapStates(playerState);
                chosenPiece = nullptr;
                if (isDraw() && isGameFinished != GameConditions::NONE)
                {
                    isGameFinished = GameConditions::DRAW;
                }
                if (!board.hasPossibleMoves(player2.getPlayerColor()) &&
                    board.IsKingUnderCheck(player2.getPlayerColor()) &&
                    isGameFinished != GameConditions::NONE)
                {
                    isGameFinished = GameConditions::WHITEWINS;
                }

                else if (!board.hasPossibleMoves(player1.getPlayerColor()) &&
                         board.IsKingUnderCheck(player1.getPlayerColor()) &&
                         isGameFinished != GameConditions::NONE)
                {
                    isGameFinished = GameConditions::BLACKWINS;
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

void Game::DrawBoard(const PieceAssets &assets, const Font &font) const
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

    const int tileSize = boardSize / 8;
    const int fontSize = 16;

    for (int i = 0; i < 8; ++i)
    {
        const int fileCenterX = boardOffset + i * tileSize + tileSize / 2;
        const int rankCenterY = boardOffset + i * tileSize + tileSize / 2;

        const char fileLabel[] = {
            static_cast<char>('a' + i),
            '\0'};
        const char rankLabel[] = {
            static_cast<char>('8' - i),
            '\0'};

        DrawTextEx(font, fileLabel,
                   Vector2(fileCenterX - MeasureText(fileLabel, fontSize) / 2,
                           boardOffset + boardSize + 6),
                   fontSize,
                   1.0f,
                   RAYWHITE);

        DrawTextEx(font, rankLabel,
                   Vector2(
                       boardOffset - 22,
                       rankCenterY - fontSize / 2),
                   fontSize,
                   1.0f, RAYWHITE);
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
        board.AddToMoveHistory(chosenPiece->getPosition(), target, chosenPiece->getType(), chosenPiece->getColor());
        board.MovePiece(chosenPiece->getPosition(), target);
        if (!board.hasPossibleMoves(player2.getPlayerColor()) &&
            board.IsKingUnderCheck(player2.getPlayerColor()) &&
            isGameFinished == GameConditions::NONE)
        {
            isGameFinished = GameConditions::WHITEWINS;
        }

        else if (!board.hasPossibleMoves(player1.getPlayerColor()) &&
                 board.IsKingUnderCheck(player1.getPlayerColor()) &&
                 isGameFinished == GameConditions::NONE)
        {
            isGameFinished = GameConditions::BLACKWINS;
        }
        else if (isDraw() && isGameFinished == GameConditions::DRAW)
        {
            isGameFinished = GameConditions::DRAW;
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

bool Game::isDraw()
{
    if (board.hasInsufficientMaterial(player1.getPlayerColor()) &&
        board.hasInsufficientMaterial(player2.getPlayerColor()))
    {
        isGameFinished = GameConditions::DRAW;
        return true;
    }
    if ((TimerDone(&player1.getPlayerTimer()) && board.hasInsufficientMaterial(player2.getPlayerColor())) ||
        (TimerDone(&player2.getPlayerTimer()) && board.hasInsufficientMaterial(player1.getPlayerColor())))
    {
        isGameFinished = GameConditions::DRAW;
        return true;
    }
    if (!board.hasPossibleMoves(player1.getPlayerColor()) ||
        !board.hasPossibleMoves(player2.getPlayerColor()))
    {
        isGameFinished = GameConditions::DRAW;
        return true;
    }

    return false;
}

void Game::DrawUI(const PieceAssets &assets, const Font &font) const
{
    constexpr int clockWidth = 90;
    constexpr int clockHeight = 48;
    constexpr int gap = 12;

    const bool whiteActive =
        player1.getCurrentState() == &Play::getInstance();

    const auto drawClock = [](const Font font, const Timer &timer,
                              bool active, bool alignLeft, int x, int y)
    {
        const int totalSeconds = timer.Time > 0.0f
                                     ? static_cast<int>(timer.Time)
                                     : 0;
        const bool lowTime = totalSeconds <= 20;

        const Color background = active
                                     ? (lowTime ? Color{150, 50, 48, 255} : Color{255, 255, 255, 255})
                                     : Color{49, 46, 43, 255};

        const Color textColor = active
                                    ? (lowTime ? Color{255, 255, 255, 255} : Color{38, 36, 33, 255})
                                    : Color{155, 152, 148, 255};

        const Rectangle box = {
            static_cast<float>(x),
            static_cast<float>(y),
            static_cast<float>(clockWidth),
            static_cast<float>(clockHeight)};

        DrawRectangleRounded(box, 0.16f, 8, background);

        const char *timeText = TextFormat("%02d:%02d", totalSeconds / 60, totalSeconds % 60);
        constexpr float fontSize = 26.0f;
        constexpr float spacing = 1.0f;
        constexpr float paddingX = 16.0f;

        const Vector2 textSize = MeasureTextEx(font, timeText, fontSize, spacing);
        const float textX = alignLeft
                                ? box.x + paddingX
                                : box.x + box.width - textSize.x - paddingX;
        const float textY = box.y + (box.height - textSize.y) * 0.5f;

        DrawTextEx(font, timeText, {textX, textY}, fontSize, spacing, textColor);
    };

    drawClock(font, player2.getPlayerTimer(), !whiteActive, true,
              boardOffset, boardOffset - clockHeight - gap);

    drawClock(font, player1.getPlayerTimer(), whiteActive, false,
              boardOffset + boardSize - clockWidth,
              boardOffset + boardSize + gap + 15);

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

    const auto &moves = board.getMoveHistory();

    Rectangle panel = {
        boardOffset + boardSize + 20.0f,
        static_cast<float>(boardOffset),
        280.0f,
        static_cast<float>(boardSize)};

    const float numWidth = 45.0f;
    const float colWidth = 120.0f;
    const float rowHeight = 30.0f;
    const float fontSize = 24.0f;
    const float spacing = 1.0f;
    const float scrollStep = 36.0f;

    static float scrollY = 0.0f;

    if (CheckCollisionPointRec(GetMousePosition(), panel))
    {
        scrollY += GetMouseWheelMove() * scrollStep;
    }

    size_t totalRows = (moves.size() + 1) / 2;
    float contentHeight = static_cast<float>(totalRows) * rowHeight;
    float minScrollY = std::min(0.0f, panel.height - contentHeight);

    if (scrollY > 0.0f)
        scrollY = 0.0f;
    if (scrollY < minScrollY)
        scrollY = minScrollY;

    DrawRectangleRec(panel, Fade(BLACK, 0.35f));
    DrawRectangleLinesEx(panel, 1.0f, GRAY);

    BeginScissorMode(
        static_cast<int>(panel.x),
        static_cast<int>(panel.y),
        static_cast<int>(panel.width),
        static_cast<int>(panel.height));

    for (size_t i = 0; i < moves.size(); ++i)
    {
        size_t row = i / 2;
        bool isBlack = (moves[i].color == PieceColor::Black);
        float posY = panel.y + 20.0f + static_cast<float>(row) * rowHeight + scrollY;

        if (posY + rowHeight < panel.y || posY > panel.y + panel.height)
            continue;

        if (!isBlack)
        {
            std::string moveNum = std::to_string(row + 1) + ".";
            DrawTextEx(font, moveNum.c_str(),
                       Vector2{panel.x + 8.0f, posY},
                       fontSize, spacing, GRAY);
        }

        float posX = panel.x + 8.0f + numWidth + (isBlack ? colWidth : 0.0f);
        if (moves[i].piece != PieceType::Pawn)
        {
            DrawTextureEx(assets.get(moves[i].color, moves[i].piece),
                          Vector2(posX, posY),
                          0.0f,
                          0.15f,
                          WHITE);
            DrawTextEx(font, moves[i].square.c_str(),
                       Vector2{posX + 30, posY},
                       fontSize, spacing, RAYWHITE);
        }
        else
        {
            DrawTextEx(font, moves[i].square.c_str(),
                       Vector2{posX, posY},
                       fontSize, spacing, RAYWHITE);
        }
    }

    EndScissorMode();

    if (isGameFinished != GameConditions::NONE)
    {
        const char *resultText = "DRAW";

        if (isGameFinished == GameConditions::WHITEWINS)
            resultText = "WHITE WINS";
        else if (isGameFinished == GameConditions::BLACKWINS)
            resultText = "BLACK WINS";

        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(),
                      Fade(BLACK, 0.7f));

        const int fontSize = 42;
        DrawTextEx(font, resultText,
                   Vector2((GetScreenWidth() - MeasureText(resultText, fontSize)) / 2,
                           GetScreenHeight() / 2 - 60),
                   fontSize,
                   1.0f,
                   RAYWHITE);

        const Rectangle button = {
            GetScreenWidth() / 2.0f - 110,
            GetScreenHeight() / 2.0f + 20,
            220,
            56};

        DrawRectangleRounded(button, 0.25f, 8, Color{70, 95, 125, 255});
        DrawTextEx(font, "Play again",
                   Vector2(static_cast<int>(button.x + (button.width - MeasureText("Play again", 24)) / 2),
                           static_cast<int>(button.y + 16)),
                   24,
                   1.0f,
                   RAYWHITE);
    }
}