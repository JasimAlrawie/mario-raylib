#include "entities/Goomba.hpp"
#include "classes/Camera.hpp"
#include "classes/Dashboard.hpp"
#include "classes/Level.hpp"
#include "classes/Sound.hpp"
#include "classes/Sprites.hpp"

Goomba::Goomba(Sprites* sprites_, float x, float y, Level* level_, SoundManager* sound_)
    // Note: matches original Python super(Goomba, self).__init__(y, x - 1, 1.25)
    : EntityBase(y, x - 1.0f, 1.25f),
      sprites(sprites_),
      leftrightTrait(this, level_),
      dashboard(level_ ? level_->dashboard : nullptr),
      collision(this, level_),
      entityCollider(this),
      levelObj(level_),
      sound(sound_) {
    if (sprites) {
        auto g1 = sprites->get("goomba-1");
        auto g2 = sprites->get("goomba-2");
        if (g1 && g2) {
            animation = Animation({g1->image, g2->image});
        }
    }
    type = "Mob";
}

void Goomba::update(Camera2DGame& cam) {
    if (alive == AliveState::Alive) {
        applyGravity();
        leftrightTrait.update();
        checkEntityCollision();
        drawGoomba(cam);
    } else if (alive == AliveState::Dead) {
        onDead(cam);
    }
}

void Goomba::drawGoomba(Camera2DGame& cam) {
    if (animation.image.id != 0) {
        DrawTexture(animation.image,
                    static_cast<int>(rect.x + cam.x),
                    static_cast<int>(rect.y),
                    WHITE);
    }
    animation.update();
}

void Goomba::onDead(Camera2DGame& cam) {
    if (timer == 0.0f) {
        setPointsTextStartPosition(rect.x + 3.0f, rect.y);
    }
    if (timer < timeAfterDeath) {
        movePointsTextUpAndDraw(cam);
        drawFlatGoomba(cam);
    } else {
        alive = AliveState::Removed;
    }
    timer += 0.1f;
}

void Goomba::drawFlatGoomba(Camera2DGame& cam) {
    if (sprites) {
        auto flat = sprites->get("goomba-flat");
        if (flat && flat->image.id != 0) {
            DrawTexture(flat->image,
                        static_cast<int>(rect.x + cam.x),
                        static_cast<int>(rect.y),
                        WHITE);
        }
    }
}

void Goomba::setPointsTextStartPosition(float x, float y) {
    textPos = Vec2D(x, y);
}

void Goomba::movePointsTextUpAndDraw(Camera2DGame& cam) {
    textPos.y -= 0.5f;
    if (dashboard) {
        dashboard->drawText("100", textPos.x + cam.x, textPos.y, 8);
    }
}

void Goomba::checkEntityCollision() {
    if (!levelObj) return;
    for (auto& ent : levelObj->entityList) {
        if (!ent || ent.get() == this || ent->alive != AliveState::Alive) continue;
        CollisionState state = entityCollider.check(ent.get());
        if (state.isColliding && ent->type == "Mob") {
            onCollisionWithMob(ent.get(), state);
        }
    }
}

void Goomba::onCollisionWithMob(EntityBase* mob, const CollisionState& state) {
    if (state.isColliding && mob->alive == AliveState::Alive && mob->bouncing) {
        alive = AliveState::Dead;
        if (sound) sound->playSFX(sound->brick_bump);
    }
}
