#pragma once

class EntityBase;
class Level;

class Collider {
public:
    EntityBase* entity = nullptr;
    Level* levelObj = nullptr;

    Collider() = default;
    Collider(EntityBase* entity_, Level* level_);

    void checkX();
    void checkY();
    bool rightLevelBorderReached();
    bool leftLevelBorderReached();
};
