#include "entities/Koopa.hpp"
#include "classes/Camera.hpp"
#include "classes/Dashboard.hpp"
#include "classes/Level.hpp"
#include "classes/Sound.hpp"
#include "classes/Sprites.hpp"

Koopa::Koopa(Sprites* sprites_, float x, float y, Level* level_, SoundManager* sound_)
    // Note: matches original Python super(Koopa, self).__init__(y - 1, x, 1.25)
    : EntityBase(y - 1.0f, x, 1.25f),
      sprites(sprites_),
      leftrightTrait(this, level_),
      dashboard(level_ ? level_->dashboard : nullptr),
      collision(this, level_),
      entityCollider(this),
      levelObj(level_),
      sound(sound_) {
    if (sprites) {
        auto k1 = sprites->get("koopa-1");
        auto k2 = sprites->get("koopa-2");
        if (k1 && k2) {
            animation = Animation({k1->image, k2->image});
        }
    }
    timer = 0.0f;
    timeAfterDeath = 35.0f;
    type = "Mob";
}

void Koopa::update(Camera2DGame& cam) {
    if (alive == AliveState::Dead) {
        alive = AliveState::Removed;
        return;
    }
    if (alive == AliveState::Alive && active && !bouncing) {
        updateAlive(cam);
        checkEntityCollision();
    } else if (alive == AliveState::Alive && !active && !bouncing) {
        sleepingInShell(cam);
        checkEntityCollision();
    } else if (alive == AliveState::Alive && bouncing) {
        shellBouncing(cam);
        checkEntityCollision();
    }
}

void Koopa::drawKoopa(Camera2DGame& cam) {
    if (animation.image.id == 0) return;
    float px = rect.x + cam.x;
    float py = rect.y - 32.0f;
    if (leftrightTrait.direction == -1) {
        DrawTexture(animation.image, static_cast<int>(px), static_cast<int>(py), WHITE);
    } else {
        float w = static_cast<float>(animation.image.width);
        float h = static_cast<float>(animation.image.height);
        Rectangle src = {0.0f, 0.0f, -w, h};
        Rectangle dst = {px, py, w, h};
        DrawTexturePro(animation.image, src, dst, {0.0f, 0.0f}, 0.0f, WHITE);
    }
}

void Koopa::shellBouncing(Camera2DGame& cam) {
    leftrightTrait.speed = 4.0f;
    applyGravity();
    leftrightTrait.update();
    if (sprites) {
        auto hiding = sprites->get("koopa-hiding");
        if (hiding) animation.image = hiding->image;
    }
    drawKoopa(cam);
}

void Koopa::sleepingInShell(Camera2DGame& cam) {
    if (timer < timeAfterDeath) {
        if (sprites) {
            auto hiding = sprites->get("koopa-hiding");
            if (hiding && hiding->image.id != 0) {
                DrawTexture(hiding->image,
                            static_cast<int>(rect.x + cam.x),
                            static_cast<int>(rect.y - 32.0f),
                            WHITE);
            }
        }
    } else {
        alive = AliveState::Alive;
        active = true;
        bouncing = false;
        leftrightTrait.speed = 1.0f;
        timer = 0.0f;
        if (sprites) {
            auto k1 = sprites->get("koopa-1");
            auto k2 = sprites->get("koopa-2");
            if (k1 && k2) {
                animation = Animation({k1->image, k2->image});
            }
        }
    }
    timer += 0.1f;
}

void Koopa::updateAlive(Camera2DGame& cam) {
    applyGravity();
    leftrightTrait.update();
    animation.update();
    drawKoopa(cam);
}

void Koopa::checkEntityCollision() {
    if (!levelObj) return;
    for (auto& ent : levelObj->entityList) {
        if (!ent || ent.get() == this || ent->alive != AliveState::Alive) continue;
        CollisionState state = entityCollider.check(ent.get());
        if (state.isColliding && ent->type == "Mob") {
            onCollisionWithMob(ent.get(), state);
        }
    }
}

void Koopa::onCollisionWithMob(EntityBase* mob, const CollisionState& state) {
    if (state.isColliding && mob->alive == AliveState::Alive && mob->bouncing) {
        alive = AliveState::Dead;
        if (sound) sound->playSFX(sound->brick_bump);
    }
}
