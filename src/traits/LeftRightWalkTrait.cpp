#include "traits/LeftRightWalkTrait.hpp"
#include "entities/EntityBase.hpp"
#include "classes/Level.hpp"
#include <cstdlib>

LeftRightWalkTrait::LeftRightWalkTrait(EntityBase* entity_, Level* level_)
    : entity(entity_), collDetection(entity_, level_) {
    direction = (std::rand() % 2 == 0) ? -1 : 1;
    speed = 1.0f;
    if (entity) {
        entity->vel.x = speed * static_cast<float>(direction);
    }
}

void LeftRightWalkTrait::update() {
    if (!entity) return;
    if (entity->vel.x == 0.0f) {
        direction *= -1;
    }
    entity->vel.x = speed * static_cast<float>(direction);
    moveEntity();
}

void LeftRightWalkTrait::moveEntity() {
    if (!entity) return;
    entity->rect.y += entity->vel.y;
    collDetection.checkY();
    entity->rect.x += entity->vel.x;
    collDetection.checkX();
}
