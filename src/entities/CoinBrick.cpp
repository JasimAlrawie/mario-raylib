#include "entities/CoinBrick.hpp"
#include "classes/Camera.hpp"
#include "classes/Sprites.hpp"

CoinBrick::CoinBrick(Sprites* sprites_, float x, float y, SoundManager* sound_, Dashboard* dashboard_, float gravity_)
    : EntityBase(x, y, gravity_),
      sprites(sprites_),
      sound(sound_),
      dashboard(dashboard_),
      item(sprites_, x * 32.0f, y * 32.0f) {
    if (sprites) {
        auto sp = sprites->get("bricks");
        if (sp) image = sp->image;
    }
    type = "Block";
    triggered = false;
}

void CoinBrick::update(Camera2DGame& cam) {
    if (alive != AliveState::Alive || triggered) {
        if (sprites) {
            auto emptySp = sprites->get("empty");
            if (emptySp) image = emptySp->image;
        }
        item.spawnCoin(cam, sound, dashboard);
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
    if (image.id != 0) {
        DrawTexture(image,
                    static_cast<int>(rect.x + cam.x),
                    static_cast<int>(rect.y - 1.0f),
                    WHITE);
    }
}
