#pragma once
#include "Player.h"

class Player;

class PlayerState
{
public:
    virtual void toggle(Player *player) = 0;
    virtual ~PlayerState() {};

private:
};

class Wait : public PlayerState
{
public:
    void toggle(Player *player) override;
    static PlayerState &getInstance();

private:
    Wait() {};
    Wait(const Wait &other);
    Wait &operator=(const Wait &other);
};

class Play : public PlayerState
{
public:
    void toggle(Player *player) override;
    static PlayerState &getInstance();

private:
    Play() {};
    Play(const Play &other);
    Play &operator=(const Play &other);
};

class Pass : public PlayerState
{
public:
    void toggle(Player *player) override;
    static PlayerState &getInstance();

private:
    Pass() {};
    Pass(const Pass &other);
    Pass &operator=(const Pass &other);
};