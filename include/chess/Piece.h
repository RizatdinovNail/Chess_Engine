#pragma once
#include <vector>
#include "utilities/ChessTypes.h"

class Piece
{
protected:
    PieceColor color;
    PieceType pieceType;
    Vector2 position;
    Vector2 DEFAULT_POSITION;

public:
    explicit Piece(PieceColor c, PieceType t, Vector2 p) : color(c), pieceType(t), position(p)
    {
        DEFAULT_POSITION = position;
    };
    virtual ~Piece() = default;
    PieceColor getColor() const { return color; }
    PieceType getType() const { return pieceType; }
    Vector2 getPosition() const { return position; }
    virtual void Move(Vector2 mousePosition) { position = mousePosition; }
    virtual std::vector<Vector2> GetLegalMoves() { return {}; }

private:
};

class Pawn : public Piece
{
public:
    explicit Pawn(PieceColor c, PieceType t, Vector2 p) : Piece(c, t, p) {}

    std::vector<Vector2> GetLegalMoves() override
    {
        if (getColor() == PieceColor::Black)
        {
            if (position.y == DEFAULT_POSITION.y)
            {
                return {Vector2(position.x, position.y + 1), Vector2(position.x, position.y + 2)};
            }
            return {Vector2(position.x, position.y + 1)};
        }
        else if (position.y == DEFAULT_POSITION.y)
        {
            return {Vector2(position.x, position.y - 1), Vector2(position.x, position.y - 2)};
        }
        return {Vector2(position.x, position.y - 1)};
    }
};

class Knight : public Piece
{
public:
    explicit Knight(PieceColor c, PieceType t, Vector2 p) : Piece(c, t, p) {}

    std::vector<Vector2> GetLegalMoves() override
    {
        if (getColor() == PieceColor::Black)
        {
            return {Vector2(position.x - 1, position.y)};
        }
        return {Vector2(position.x + 1, position.y)};
    }
};

class Bishop : public Piece
{
public:
    explicit Bishop(PieceColor c, PieceType t, Vector2 p) : Piece(c, t, p) {}

    std::vector<Vector2> GetLegalMoves() override
    {
        if (getColor() == PieceColor::Black)
        {
            return {Vector2(position.x - 1, position.y)};
        }
        return {Vector2(position.x + 1, position.y)};
    }
};

class Rook : public Piece
{
public:
    explicit Rook(PieceColor c, PieceType t, Vector2 p) : Piece(c, t, p) {}

    std::vector<Vector2> GetLegalMoves() override
    {
        if (getColor() == PieceColor::Black)
        {
            return {Vector2(position.x - 1, position.y)};
        }
        return {Vector2(position.x + 1, position.y)};
    }
};

class Queen : public Piece
{
public:
    explicit Queen(PieceColor c, PieceType t, Vector2 p) : Piece(c, t, p) {}

    std::vector<Vector2> GetLegalMoves() override
    {
        if (getColor() == PieceColor::Black)
        {
            return {Vector2(position.x - 1, position.y)};
        }
        return {Vector2(position.x + 1, position.y)};
    }
};

class King : public Piece
{
public:
    explicit King(PieceColor c, PieceType t, Vector2 p) : Piece(c, t, p) {}

    std::vector<Vector2> GetLegalMoves() override
    {
        if (getColor() == PieceColor::Black)
        {
            return {Vector2(position.x - 1, position.y)};
        }
        return {Vector2(position.x + 1, position.y)};
    }
};