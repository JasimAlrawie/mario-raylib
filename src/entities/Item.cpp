#include "entities/Item.hpp"
#include "classes/Camera.hpp"
#include "classes/Dashboard.hpp"
#include "classes/Sound.hpp"
#include "classes/Sprites.hpp"

Item::Item(Sprites* sprites, float x, float y)
    : itemPos(x, y), itemVel(0.0f, 0.0f) {
    if (sprites) {
        auto sp = sprites->get("coin-item");
        if (sp && sp->animation) {
            coinAnimation = *sp->animation;
        }
    }
}

void Item::spawnCoin(Camera2DGame& cam, SoundManager* sound, Dashboard* dashboard) {
    if (!soundPlayed) {
        soundPlayed = true;
        if (dashboard) dashboard->points += 100;
        if (sound) sound->playSFX(sound->coin);
    }
    coinAnimation.update();
    if (coinAnimation.timer < 45) {
        if (coinAnimation.timer < 15) {
            itemVel.y -= 0.5f;
            itemPos.y += itemVel.y;
        } else {
            itemVel.y += 0.5f;
            itemPos.y += itemVel.y;
        }
        if (coinAnimation.image.id != 0) {
            DrawTexture(coinAnimation.image,
                        static_cast<int>(itemPos.x + cam.x),
                        static_cast<int>(itemPos.y),
                        WHITE);
        }
    } else if (coinAnimation.timer < 80) {
        itemVel.y = -0.75f;
        itemPos.y += itemVel.y;
        if (dashboard) {
            dashboard->drawText("100", itemPos.x + 3.0f + cam.x, itemPos.y, 8);
        }
    }
}
