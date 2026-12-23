#include "classes/Pause.hpp"
#include "classes/Dashboard.hpp"
#include "classes/GaussianBlur.hpp"
#include "classes/Spritesheet.hpp"
#include "entities/Mario.hpp"

Pause::Pause(Mario* entity_, Dashboard* dashboard_, RenderTexture2D* screenTarget_)
    : entity(entity_), dashboard(dashboard_), screenTarget(screenTarget_) {
    Spritesheet sheet("./img/title_screen.png");
    if (sheet.loaded) {
        dot = sheet.imageAt(0, 150, 2, true, false, {255, 0, 220, 255}, true, 16, 16, WHITE);
        grayDot = sheet.imageAt(20, 150, 2, true, false, {255, 0, 220, 255}, true, 16, 16, GRAY);
    } else {
        dot = Spritesheet::makeSolidTexture(16, 16, WHITE);
        grayDot = Spritesheet::makeSolidTexture(16, 16, GRAY);
    }
    createBackgroundBlur();
}

Pause::~Pause() {
    if (pauseBg.id != 0) UnloadTexture(pauseBg);
    if (dot.id != 0) UnloadTexture(dot);
    if (grayDot.id != 0) UnloadTexture(grayDot);
}

void Pause::update() {
    if (pauseBg.id != 0) {
        DrawTexture(pauseBg, 0, 0, WHITE);
    } else {
        ClearBackground(BLACK);
    }

    if (dashboard) {
        dashboard->drawText("PAUSED", 120.0f, 160.0f, 68);
        dashboard->drawText("CONTINUE", 150.0f, 280.0f, 32);
        dashboard->drawText("BACK TO MENU", 150.0f, 320.0f, 32);
    }
    drawDot();
    checkInput();
}

void Pause::drawDot() const {
    if (state == 0) {
        if (dot.id != 0) DrawTexture(dot, 100, 275, WHITE);
        if (grayDot.id != 0) DrawTexture(grayDot, 100, 315, WHITE);
    } else if (state == 1) {
        if (dot.id != 0) DrawTexture(dot, 100, 315, WHITE);
        if (grayDot.id != 0) DrawTexture(grayDot, 100, 275, WHITE);
    }
}

void Pause::checkInput() {
    if (!entity) return;
    if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_F5)) {
        entity->pause = false;
    } else if (IsKeyPressed(KEY_ENTER)) {
        if (state == 0) {
            entity->pause = false;
        } else if (state == 1) {
            entity->restart = true;
        }
    } else if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_K)) {
        if (state > 0) state -= 1;
    } else if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_J)) {
        if (state < 1) state += 1;
    }
}

void Pause::createBackgroundBlur() {
    if (!screenTarget) return;
    if (pauseBg.id != 0) {
        UnloadTexture(pauseBg);
        pauseBg = {};
    }
    Image img = LoadImageFromTexture(screenTarget->texture);
    GaussianBlur blur(7);
    pauseBg = blur.filter(img);
    UnloadImage(img);
}
