#include "entities/CoinBox.hpp"
#include "classes/Camera.hpp"
#include "classes/Sprites.hpp"

CoinBox::CoinBox(Sprites* sprites_, float x, float y, SoundManager* sound_, Dashboard* dashboard_, float gravity_)
    : EntityBase(x, y, gravity_),
      sprites(sprites_),
      sound(sound_),
      dashboard(dashboard_),
      item(sprites_, x * 32.0f, y * 32.0f) {
    if (sprites) {
        auto sp = sprites->get("CoinBox");
        if (sp && sp->animation) {
            animation = *sp->animation;
        }
    }
    type = "Block";
    triggered = false;
}

void CoinBox::update(Camera2DGame& cam) {
    if (alive == AliveState::Alive && !triggered) {
        animation.update();
    } else {
        if (sprites) {
            auto emptySp = sprites->get("empty");
            if (emptySp) animation.image = emptySp->image;
        }
        item.spawnCoin(cam, sound, dashboard);
        if (time < maxTime) {
            time += 1;
            rect.y -= bounceVel;
        } else if (time < maxTime * 2) {
            time += 1;
            rect.y += bounceVel;
        }
    }

    if (sprites) {
        auto skySp = sprites->get("sky");
        if (skySp && skySp->image.id != 0) {
            DrawTexture(skySp->image,
                        static_cast<int>(rect.x + cam.x),
                        static_cast<int>(rect.y + 2.0f),
                        WHITE);
        }
    }
    if (animation.image.id != 0) {
        DrawTexture(animation.image,
                    static_cast<int>(rect.x + cam.x),
                    static_cast<int>(rect.y - 1.0f),
                    WHITE);
    }
}
