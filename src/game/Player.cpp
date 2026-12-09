#include "game/Player.h"
#include "game/PlayerStates.h"

void Player::setState(PlayerState &newState)
{
    currentState = &newState;
}

void Player::toggle()
{
    currentState->toggle(this);
}