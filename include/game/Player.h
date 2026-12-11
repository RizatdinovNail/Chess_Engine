#pragma once
#include <utilities/Timer.h>
#include <vector>
#include "utilities/ChessTypes.h"

enum class PieceColor;

class PlayerState;
class Piece;

class Player
{
protected:
    PieceColor pieceColor;
    PlayerState *currentState;
    float remaining_time = 600;
    Timer playerTimer = {600};
    std::vector<PieceType> capturedPieces;

public:
    explicit Player(PieceColor c) : pieceColor(c)
    {
    }
    virtual ~Player() = default;
    inline PieceColor getPlayerColor() const { return pieceColor; }

    void setState(PlayerState &newState);
    void toggle();
    inline PlayerState *getCurrentState() const { return currentState; }
    void UpdateTime(float);
    float getCurrentTime() const;
    Timer &getPlayerTimer();
    const Timer &getPlayerTimer() const;
    void addCapturedPiece(PieceType type) { capturedPieces.push_back(type); }
    const std::vector<PieceType> &getCapturedPieces() const { return capturedPieces; }

private:
};

class Player1 : public Player
{
public:
    explicit Player1(PieceColor c) : Player(c) {}
};

class Player2 : public Player
{
public:
    explicit Player2(PieceColor c) : Player(c) {}
};