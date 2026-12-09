#pragma once
#include <vector>
enum class PieceColor;

class PlayerState;
class Piece;

class Player
{
protected:
    PieceColor pieceColor;
    PlayerState *currentState;
    // std::vector<Piece> capturedPieces;

public:
    explicit Player(PieceColor c) : pieceColor(c) {}
    virtual ~Player() = default;
    inline PieceColor getPlayerColor() const { return pieceColor; }

    void setState(PlayerState &newState);
    void toggle();
    inline PlayerState *getCurrentState() const { return currentState; }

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