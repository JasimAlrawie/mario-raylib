#include "traits/JumpTrait.hpp"
#include "entities/Mario.hpp"
#include "classes/Sound.hpp"
#include <algorithm>

JumpTrait::JumpTrait(Mario* entity_) : entity(entity_) {
    if (entity) {
        deaccelerationHeight = std::max(
            10.0f,
            jumpHeight - ((verticalSpeed * verticalSpeed) / (2.0f * entity->gravity))
        );
    }
}

void JumpTrait::jump(bool jumping) {
    if (!entity) return;

    if (jumping) {
        if (entity->onGround) {
            if (entity->sound) {
                entity->sound->playSFX(entity->sound->jump);
            }
            entity->vel.y = verticalSpeed;
            entity->inAir = true;
            initialHeight = entity->rect.y;
            entity->inJump = true;
            entity->obeyGravity = false; // always reach maximum height
        }
    }

    if (entity->inJump) {
        if ((initialHeight - entity->rect.y) >= deaccelerationHeight || entity->vel.y >= 0.0f) {
            entity->inJump = false;
            entity->obeyGravity = true;
        }
    }
}

void JumpTrait::reset() {
    if (entity) {
        entity->inAir = false;
    }
}
