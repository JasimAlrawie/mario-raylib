#include "traits/GoTrait.hpp"
#include "classes/Camera.hpp"
#include "entities/Mario.hpp"
#include <cmath>

GoTrait::GoTrait(Animation animation_, Camera2DGame* camera_, Mario* entity_)
    : animation(std::move(animation_)), camera(camera_), entity(entity_) {}

void GoTrait::update() {
    if (!entity) return;

    if (boost) {
        maxVel = 5.0f;
        animation.deltaTime = 4;
    } else {
        animation.deltaTime = 7;
        if (std::fabs(entity->vel.x) > 3.2f) {
            entity->vel.x = 3.2f * static_cast<float>(heading);
        }
        maxVel = 3.2f;
    }

    if (direction != 0) {
        heading = direction;
        if (heading == 1) {
            if (entity->vel.x < maxVel) {
                entity->vel.x += accelVel * static_cast<float>(heading);
            }
        } else {
            if (entity->vel.x > -maxVel) {
                entity->vel.x += accelVel * static_cast<float>(heading);
            }
        }

        if (!entity->inAir) {
            animation.update();
        } else {
            animation.inAir();
        }
    } else {
        if (entity->vel.x > 0.0f) {
            entity->vel.x -= decelVel;
            if (entity->vel.x < 0.0f) entity->vel.x = 0.0f;
        } else if (entity->vel.x < 0.0f) {
            entity->vel.x += decelVel;
            if (entity->vel.x > 0.0f) entity->vel.x = 0.0f;
        }
        if (std::fabs(entity->vel.x) < 0.05f) {
            entity->vel.x = 0.0f;
            if (entity->inAir) {
                animation.inAir();
            } else {
                animation.idle();
            }
        } else if (!entity->inAir) {
            animation.update();
        } else {
            animation.inAir();
        }
    }
}

void GoTrait::updateAnimation(const Animation& newAnimation) {
    animation = newAnimation;
}

void GoTrait::drawEntity() const {
    if (!entity || animation.image.id == 0) return;
    if ((entity->invincibilityFrames / 2) % 2 != 0) return;
    Vec2D pos = entity->getPos();
    float w = static_cast<float>(animation.image.width);
    float h = static_cast<float>(animation.image.height);
    if (heading == 1) {
        DrawTexture(animation.image, static_cast<int>(pos.x), static_cast<int>(pos.y), WHITE);
    } else if (heading == -1) {
        Rectangle src = {0.0f, 0.0f, -w, h};
        Rectangle dst = {pos.x, pos.y, w, h};
        DrawTexturePro(animation.image, src, dst, {0.0f, 0.0f}, 0.0f, WHITE);
    }
}
