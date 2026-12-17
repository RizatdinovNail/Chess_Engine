#pragma once
#include "chess/Piece.h"
#include <array>
#include <memory>
#include <map>

struct PieceAssets;

struct BoardPosition;

struct MoveEntry
{
    std::string square;
    PieceType piece;
    PieceColor color;
};

class Board
{
public:
    Board();
    ~Board() = default;
    bool isInside(int, int) const;
    bool isEmpty(int, int) const;
    bool hasEnemyPiece(int, int, PieceColor) const;
    bool hasFriendlyPiece(int, int, PieceColor) const;
    bool MovePiece(BoardPosition, BoardPosition);
    bool IsKingUnderCheck(PieceColor);
    Piece *GetPieceAt(int, int) const;
    bool IsMoveLegal(const Piece *, BoardPosition, BoardPosition);
    bool hasInsufficientMaterial(PieceColor) const;
    bool hasPossibleMoves(PieceColor);
    void AddToMoveHistory(BoardPosition, BoardPosition, PieceType, PieceColor);
    std::vector<MoveEntry> getMoveHistory() const;

private:
    std::array<std::array<std::unique_ptr<Piece>, 8>, 8> squares{};
    Piece *chosenPiece = nullptr;
    Piece *previousPiece = nullptr;
    std::vector<MoveEntry> moveHistory;
    std::string PositionToChess(const BoardPosition &) const;
};
