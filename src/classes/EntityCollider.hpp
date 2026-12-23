#pragma once

#include <raylib.h>

class EntityBase;

struct CollisionState {
    bool isColliding = false;
    bool isTop = false;

    CollisionState(bool colliding = false, bool top = false)
        : isColliding(colliding), isTop(top) {}
};

class EntityCollider {
public:
    EntityBase* entity = nullptr;

    EntityCollider() = default;
    explicit EntityCollider(EntityBase* entity_);

    CollisionState check(const EntityBase* target) const;
    CollisionState determineSide(const Rectangle& rect1, const Rectangle& rect2) const;
};
