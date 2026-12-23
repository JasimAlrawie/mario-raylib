#pragma once

#include "classes/Maths.hpp"

class EntityBase;

class Camera2DGame {
public:
    Vec2D pos{};
    EntityBase* entity = nullptr;
    float x = 0.0f;
    float y = 0.0f;

    Camera2DGame() = default;
    Camera2DGame(Vec2D pos_, EntityBase* entity_);

    void move();
};
