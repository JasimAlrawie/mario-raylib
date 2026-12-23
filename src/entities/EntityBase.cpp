#include "entities/EntityBase.hpp"
#include <cmath>

EntityBase::EntityBase(float x, float y, float gravity_)
    : rect{x * 32.0f, y * 32.0f, 32.0f, 32.0f}, gravity(gravity_) {}

void EntityBase::applyGravity() {
    if (obeyGravity) {
        vel.y += gravity;
        if (vel.y > 15.0f) {
            vel.y = 15.0f; // Prevent tunneling through 32px tiles
        }
    }
}

void EntityBase::onFallOutOfBounds() {
    alive = AliveState::Removed;
}

Vec2D EntityBase::getPosIndex() const {
    return Vec2D(std::floor(rect.x / 32.0f), std::floor(rect.y / 32.0f));
}

Vec2D EntityBase::getPosIndexAsFloat() const {
    return Vec2D(rect.x / 32.0f, rect.y / 32.0f);
}
