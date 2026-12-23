#pragma once

#include "classes/Animation.hpp"
#include "entities/EntityBase.hpp"
#include "entities/Item.hpp"

class Sprites;
class SoundManager;
class Dashboard;

class CoinBox : public EntityBase {
public:
    Sprites* sprites = nullptr;
    Animation animation;
    int time = 0;
    int maxTime = 10;
    SoundManager* sound = nullptr;
    Dashboard* dashboard = nullptr;
    float bounceVel = 1.0f;
    Item item;

    CoinBox(Sprites* sprites_, float x, float y, SoundManager* sound_, Dashboard* dashboard_, float gravity_ = 0.0f);
    void update(Camera2DGame& cam) override;
};
