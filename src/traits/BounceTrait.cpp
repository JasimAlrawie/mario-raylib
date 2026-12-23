#include "traits/BounceTrait.hpp"
#include "entities/EntityBase.hpp"

BounceTrait::BounceTrait(EntityBase* entity_) : entity(entity_) {}

void BounceTrait::update() {
    if (!entity) return;
    if (jump) {
        entity->vel.y = 0.0f;
        entity->vel.y -= vel;
        jump = false;
    }
}

void BounceTrait::reset() {}
