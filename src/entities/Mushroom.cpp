#include "entities/Mushroom.hpp"
#include "classes/Camera.hpp"
#include "classes/Dashboard.hpp"
#include "classes/Level.hpp"
#include "classes/Sprites.hpp"

RedMushroom::RedMushroom(Sprites* sprites_, float x, float y, Level* level_, SoundManager* sound_)
    // Note: matches original Python super(RedMushroom, self).__init__(y, x - 1, 1.25)
    : EntityBase(y, x - 1.0f, 1.25f),
      sprites(sprites_),
      leftrightTrait(this, level_),
      dashboard(level_ ? level_->dashboard : nullptr),
      collision(this, level_),
      entityCollider(this),
      levelObj(level_),
      sound(sound_) {
    if (sprites) {
        auto m = sprites->get("mushroom");
        if (m) {
            animation = Animation({m->image});
        }
    }
    type = "Mob";
}

void RedMushroom::update(Camera2DGame& cam) {
    if (alive == AliveState::Alive) {
        applyGravity();
        leftrightTrait.update();
        drawRedMushroom(cam);
    } else if (alive == AliveState::Dead) {
        onDead(cam);
    }
}

void RedMushroom::drawRedMushroom(Camera2DGame& cam) {
    if (animation.image.id != 0) {
        DrawTexture(animation.image,
                    static_cast<int>(rect.x + cam.x),
                    static_cast<int>(rect.y),
                    WHITE);
    }
    animation.update();
}

void RedMushroom::onDead(Camera2DGame& cam) {
    if (timer == 0.0f) {
        setPointsTextStartPosition(rect.x + 3.0f, rect.y);
    }
    if (timer < timeAfterDeath) {
        movePointsTextUpAndDraw(cam);
    } else {
        alive = AliveState::Removed;
    }
    timer += 0.1f;
}

void RedMushroom::setPointsTextStartPosition(float x, float y) {
    textPos = Vec2D(x, y);
}

void RedMushroom::movePointsTextUpAndDraw(Camera2DGame& cam) {
    textPos.y -= 0.5f;
    if (dashboard) {
        dashboard->drawText("100", textPos.x + cam.x, textPos.y, 8);
    }
}
