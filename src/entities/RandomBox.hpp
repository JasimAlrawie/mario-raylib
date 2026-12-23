#pragma once

#include <string>
#include "classes/Animation.hpp"
#include "entities/EntityBase.hpp"

class Sprites;
class SoundManager;
class Dashboard;
class Level;

class RandomBox : public EntityBase {
public:
    Sprites* sprites = nullptr;
    Animation animation;
    int time = 0;
    int maxTime = 10;
    SoundManager* sound = nullptr;
    Dashboard* dashboard = nullptr;
    float bounceVel = 1.0f;
    std::string itemName;
    Level* level = nullptr;

    RandomBox(Sprites* sprites_, float x, float y, const std::string& itemName_,
              SoundManager* sound_, Dashboard* dashboard_, Level* level_, float gravity_ = 0.0f);
    void update(Camera2DGame& cam) override;
};
