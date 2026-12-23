#include "entities/RandomBox.hpp"
#include "classes/Camera.hpp"
#include "classes/Level.hpp"
#include "classes/Sound.hpp"
#include "classes/Sprites.hpp"

RandomBox::RandomBox(Sprites* sprites_, float x, float y, const std::string& itemName_,
                     SoundManager* sound_, Dashboard* dashboard_, Level* level_, float gravity_)
    : EntityBase(x, y, gravity_),
      sprites(sprites_),
      sound(sound_),
      dashboard(dashboard_),
      itemName(itemName_),
      level(level_) {
    if (sprites) {
        auto sp = sprites->get("CoinBox");
        if (sp && sp->animation) {
            animation = *sp->animation;
        }
    }
    type = "Block";
    triggered = false;
}

void RandomBox::update(Camera2DGame& cam) {
    if (alive == AliveState::Alive && !triggered) {
        animation.update();
    } else {
        if (sprites) {
            auto emptySp = sprites->get("empty");
            if (emptySp) animation.image = emptySp->image;
        }
        if (itemName == "RedMushroom" && level) {
            level->addRedMushroom(static_cast<float>(static_cast<int>(rect.y) / 32 - 1),
                                  static_cast<float>(static_cast<int>(rect.x) / 32));
            if (sound) sound->playSFX(sound->powerup_appear);
        }
        itemName.clear();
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
