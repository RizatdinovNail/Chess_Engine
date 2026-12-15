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

void Player::UpdateTime(float time)
{
    remaining_time = time;
}

float Player::getCurrentTime() const
{

    return remaining_time;
}

Timer &Player::getPlayerTimer()
{
    return playerTimer;
}

const Timer &Player::getPlayerTimer() const
{
    return playerTimer;
}
