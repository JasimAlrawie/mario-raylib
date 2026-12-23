#include "classes/Input.hpp"
#include "classes/Level.hpp"
#include "classes/Pause.hpp"
#include "entities/Mario.hpp"

Input::Input(Mario* entity_) : entity(entity_) {}

void Input::checkForInput() {
    checkForKeyboardInput();
    checkForMouseInput();
    checkForQuitAndRestartInputEvents();
}

void Input::checkForKeyboardInput() {
    if (!entity) return;

    bool left = IsKeyDown(KEY_LEFT) || (IsKeyDown(KEY_H) && !IsKeyDown(KEY_RIGHT));
    bool right = IsKeyDown(KEY_RIGHT) || (IsKeyDown(KEY_L) && !IsKeyDown(KEY_LEFT));

    if (left) {
        entity->goTrait.direction = -1;
    } else if (right) {
        entity->goTrait.direction = 1;
    } else {
        entity->goTrait.direction = 0;
    }

    bool isJumping = IsKeyDown(KEY_SPACE) || IsKeyDown(KEY_UP) || IsKeyDown(KEY_K);
    entity->jumpTrait.jump(isJumping);

    entity->goTrait.boost = IsKeyDown(KEY_LEFT_SHIFT);

    if (IsKeyPressed(KEY_G)) {
        entity->toggleAK47();
    }
    if (IsKeyPressed(KEY_R)) {
        entity->reloadAK47();
    }
    if (IsKeyDown(KEY_F) || IsKeyDown(KEY_X)) {
        entity->fireAK47();
    }
}

void Input::checkForMouseInput() {
    if (!entity || !entity->levelObj) return;
    Vector2 m = GetMousePosition();
    float mouseX = m.x;
    float mouseY = m.y;

    if (IsMouseButtonReleased(MOUSE_BUTTON_RIGHT)) {
        entity->levelObj->addKoopa(mouseY / 32.0f, mouseX / 32.0f - entity->camera.pos.x);
        entity->levelObj->addGoomba(mouseY / 32.0f, mouseX / 32.0f - entity->camera.pos.x);
        entity->levelObj->addRedMushroom(mouseY / 32.0f, mouseX / 32.0f - entity->camera.pos.x);
    }
    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
        entity->levelObj->addCoin(mouseX / 32.0f - entity->camera.pos.x, mouseY / 32.0f);
    }
}

void Input::checkForQuitAndRestartInputEvents() {
    if (!entity) return;
    if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_F5)) {
        entity->pause = true;
        if (entity->pauseObj) {
            entity->pauseObj->createBackgroundBlur();
        }
    }
}
