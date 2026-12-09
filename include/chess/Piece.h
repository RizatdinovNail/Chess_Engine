#pragma once
#include <vector>
#include "utilities/ChessTypes.h"

class Board;

struct BoardPosition
{
    int x = 0;
    int y = 0;
    BoardPosition(int x_, int y_) : x(x_), y(y_) {}
};

class Piece
{
protected:
    PieceColor color;
    PieceType pieceType;
    BoardPosition position;
    BoardPosition DEFAULT_POSITION;

public:
    explicit Piece(PieceColor c, PieceType t, BoardPosition p)
        : color(c), pieceType(t), position(p), DEFAULT_POSITION(p) {}
    virtual ~Piece() = default;
    PieceColor getColor() const { return color; }
    PieceType getType() const { return pieceType; }
    BoardPosition getPosition() const { return position; }
    virtual void Move(int x, int y) { position = BoardPosition(x, y); }
    virtual std::vector<BoardPosition> GetLegalMoves(const Board &board) const = 0;
    bool isCaptured() const { return captured; }
    void setCapturedState() { captured = !captured; }

private:
    bool captured = false;
};

class Pawn : public Piece
{
public:
    explicit Pawn(PieceColor c, PieceType t, BoardPosition p, int startRow) : Piece(c, t, p), startY(startRow) {}

    std::vector<BoardPosition> GetLegalMoves(const Board &board) const override;

private:
    int startY;
};

class Knight : public Piece
{
public:
    explicit Knight(PieceColor c, PieceType t, BoardPosition p) : Piece(c, t, p) {}

    std::vector<BoardPosition> GetLegalMoves(const Board &board) const override;
};

class Bishop : public Piece
{
public:
    explicit Bishop(PieceColor c, PieceType t, BoardPosition p) : Piece(c, t, p) {}

    std::vector<BoardPosition> GetLegalMoves(const Board &board) const override;
};

class Rook : public Piece
{
public:
    explicit Rook(PieceColor c, PieceType t, BoardPosition p) : Piece(c, t, p) {}

    std::vector<BoardPosition> GetLegalMoves(const Board &board) const override;
};

class Queen : public Piece
{
public:
    explicit Queen(PieceColor c, PieceType t, BoardPosition p) : Piece(c, t, p) {}

    std::vector<BoardPosition> GetLegalMoves(const Board &board) const override;
};

class King : public Piece
{
public:
    explicit King(PieceColor c, PieceType t, BoardPosition p) : Piece(c, t, p) {}

    std::vector<BoardPosition> GetLegalMoves(const Board &board) const override;
};