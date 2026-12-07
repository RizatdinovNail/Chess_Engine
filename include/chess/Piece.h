#pragma once
#include "utilites/ChessTypes.h"

class Piece
{
protected:
    PieceColor color;
    PieceType pieceType;

public:
    explicit Piece(PieceColor c, PieceType t) : color(c), pieceType(t) {};
    virtual ~Piece() = default;
    PieceColor getColor() const { return color; }
    PieceType getType() const { return pieceType; }

private:
};

class Pawn : public Piece
{
public:
    explicit Pawn(PieceColor c, PieceType t) : Piece(c, t) {}
};

class Knight : public Piece
{
public:
    explicit Knight(PieceColor c, PieceType t) : Piece(c, t) {}
};

class Bishop : public Piece
{
public:
    explicit Bishop(PieceColor c, PieceType t) : Piece(c, t) {}
};

class Rook : public Piece
{
public:
    explicit Rook(PieceColor c, PieceType t) : Piece(c, t) {}
};

class Queen : public Piece
{
public:
    explicit Queen(PieceColor c, PieceType t) : Piece(c, t) {}
};

class King : public Piece
{
public:
    explicit King(PieceColor c, PieceType t) : Piece(c, t) {}
};