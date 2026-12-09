#include "game/PlayerStates.h"
#include "game/Player.h"

void Wait::toggle(Player *player)
{
    // player->setState(Play::getInstance());
}

PlayerState &Wait::getInstance()
{
    static Wait singleton;
    return singleton;
}

void Play::toggle(Player *player)
{
    player->setState(Pass::getInstance());
}

PlayerState &Play::getInstance()
{
    static Play singleton;
    return singleton;
}

void Pass::toggle(Player *player)
{
    player->setState(Wait::getInstance());
}

PlayerState &Pass::getInstance()
{
    static Pass singleton;
    return singleton;
}