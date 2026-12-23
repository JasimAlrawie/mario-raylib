#pragma once

#include "classes/Animation.hpp"

class Mario;
class Camera2DGame;

class GoTrait {
public:
    Animation animation;
    int direction = 0;
    int heading = 1;
    float accelVel = 0.4f;
    float decelVel = 0.25f;
    float maxVel = 3.0f;
    bool boost = false;
    Camera2DGame* camera = nullptr;
    Mario* entity = nullptr;

    GoTrait() = default;
    GoTrait(Animation animation_, Camera2DGame* camera_, Mario* entity_);

    void update();
    void updateAnimation(const Animation& newAnimation);
    void drawEntity() const;
};
