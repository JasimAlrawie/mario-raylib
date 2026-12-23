#pragma once

#include "classes/Collider.hpp"

class EntityBase;
class Level;

class LeftRightWalkTrait {
public:
    int direction = 1;
    EntityBase* entity = nullptr;
    Collider collDetection;
    float speed = 1.0f;

    LeftRightWalkTrait() = default;
    LeftRightWalkTrait(EntityBase* entity_, Level* level_);

    void update();
    void moveEntity();
};
