#include "classes/Animation.hpp"

Animation::Animation(std::vector<Texture2D> images_,
                     Texture2D idleSprite_,
                     Texture2D airSprite_,
                     int deltaTime_)
    : images(std::move(images_)),
      timer(0),
      index(0),
      idleSprite(idleSprite_),
      airSprite(airSprite_),
      deltaTime(deltaTime_) {
    if (!images.empty()) {
        image = images[0];
    }
}

void Animation::update() {
    if (images.empty() || deltaTime <= 0) {
        return;
    }
    timer += 1;
    if (timer % deltaTime == 0) {
        if (index < static_cast<int>(images.size()) - 1) {
            index += 1;
        } else {
            index = 0;
        }
    }
    image = images[index];
}

void Animation::idle() {
    if (idleSprite.id != 0) {
        image = idleSprite;
    }
}

void Animation::inAir() {
    if (airSprite.id != 0) {
        image = airSprite;
    }
}
