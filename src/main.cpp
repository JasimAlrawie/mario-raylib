#include <raylib.h>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <string>
#include "classes/Dashboard.hpp"
#include "classes/Level.hpp"
#include "classes/Menu.hpp"
#include "classes/Pause.hpp"
#include "classes/Sound.hpp"
#include "entities/Mario.hpp"

static void EnsureAssetWorkingDirectory() {
    // Already in the right folder?
    if (FileExists("img/tiles.png") && FileExists("sprites/Mario.json")) {
        return;
    }

    // Try the executable's own directory (works when launched via shortcut or from another folder)
    const char* appDir = GetApplicationDirectory();
    if (appDir != nullptr && appDir[0] != '\0') {
        std::string candidate = std::string(appDir) + "img/tiles.png";
        if (FileExists(candidate.c_str())) {
            ChangeDirectory(appDir);
            return;
        }
        // Try parent directories (useful when running from build/Release/)
        std::string parent1 = std::string(appDir) + "../";
        if (FileExists((parent1 + "img/tiles.png").c_str())) {
            ChangeDirectory(parent1.c_str());
            return;
        }
        std::string parent2 = std::string(appDir) + "../../";
        if (FileExists((parent2 + "img/tiles.png").c_str())) {
            ChangeDirectory(parent2.c_str());
            return;
        }
    }
}

int main() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    constexpr int SCREEN_W = 640;
    constexpr int SCREEN_H = 480;
    constexpr int MAX_FPS = 60;

    InitWindow(SCREEN_W, SCREEN_H, "Super Mario running with 0 FPS");
    EnsureAssetWorkingDirectory();
    SetExitKey(KEY_NULL); // Handle Escape manually for Pause & Menu back
    SetTargetFPS(MAX_FPS);
    InitAudioDevice();

    RenderTexture2D screenTarget = LoadRenderTexture(SCREEN_W, SCREEN_H);

    bool keepRunning = true;
    while (keepRunning && !WindowShouldClose()) {
        Dashboard dashboard("./img/font.png", 8);
        SoundManager sound;
        Level level(&sound, &dashboard);
        Menu menu(&dashboard, &level, &sound);

        // Menu loop
        while (!menu.start && !menu.quitGame && !WindowShouldClose()) {
            sound.updateMusic();

            BeginTextureMode(screenTarget);
            ClearBackground({99, 173, 255, 255});
            menu.update();
            EndTextureMode();

            BeginDrawing();
            Rectangle src = {0, 0, static_cast<float>(screenTarget.texture.width),
                             -static_cast<float>(screenTarget.texture.height)};
            DrawTextureRec(screenTarget.texture, src, {0, 0}, WHITE);
            EndDrawing();
        }

        if (menu.quitGame || WindowShouldClose()) {
            keepRunning = false;
            break;
        }

        // Gameplay loop
        Mario mario(0.0f, 0.0f, &level, &dashboard, &sound, &screenTarget);

        while (!mario.restart && !WindowShouldClose()) {
            sound.updateMusic();

            char title[64];
            std::snprintf(title, sizeof(title), "Super Mario running with %d FPS", GetFPS());
            SetWindowTitle(title);

            if (mario.pause) {
                BeginDrawing();
                mario.pauseObj->update();
                EndDrawing();
            } else {
                BeginTextureMode(screenTarget);
                ClearBackground({99, 173, 255, 255});
                level.drawLevel(mario.camera);
                dashboard.update();
                mario.update();
                EndTextureMode();

                BeginDrawing();
                Rectangle src = {0, 0, static_cast<float>(screenTarget.texture.width),
                                 -static_cast<float>(screenTarget.texture.height)};
                DrawTextureRec(screenTarget.texture, src, {0, 0}, WHITE);
                EndDrawing();
            }
        }
    }

    UnloadRenderTexture(screenTarget);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}
