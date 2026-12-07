#pragma once
#include <raylib.h>
#include <array>
#include "utilities/ChessTypes.h"

struct PieceAssets
{
    std::array<std::array<Texture2D, 6>, 2> textures{};

    void load()
    {
        textures[0][0] = LoadTexture("assets/ChessPieces/pawn_white.png");
        textures[0][1] = LoadTexture("assets/ChessPieces/knight_white.png");
        textures[0][2] = LoadTexture("assets/ChessPieces/bishop_white.png");
        textures[0][3] = LoadTexture("assets/ChessPieces/rook_white.png");
        textures[0][4] = LoadTexture("assets/ChessPieces/queen_white.png");
        textures[0][5] = LoadTexture("assets/ChessPieces/king_white.png");

        textures[1][0] = LoadTexture("assets/ChessPieces/pawn_black.png");
        textures[1][1] = LoadTexture("assets/ChessPieces/knight_black.png");
        textures[1][2] = LoadTexture("assets/ChessPieces/bishop_black.png");
        textures[1][3] = LoadTexture("assets/ChessPieces/rook_black.png");
        textures[1][4] = LoadTexture("assets/ChessPieces/queen_black.png");
        textures[1][5] = LoadTexture("assets/ChessPieces/king_black.png");
    }

    Texture2D get(PieceColor color, PieceType type) const
    {
        return textures[static_cast<int>(color)][static_cast<int>(type)];
    }

    void unload()
    {
        for (auto &row : textures)
        {
            for (Texture2D tex : row)
            {
                UnloadTexture(tex);
            }
        }
    }
};