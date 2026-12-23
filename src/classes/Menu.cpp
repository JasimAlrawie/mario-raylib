#include "classes/Menu.hpp"
#include "classes/Dashboard.hpp"
#include "classes/Level.hpp"
#include "classes/Sound.hpp"
#include "classes/Spritesheet.hpp"
#include <nlohmann/json.hpp>
#include <algorithm>
#include <filesystem>
#include <fstream>

using json = nlohmann::json;
namespace fs = std::filesystem;

Menu::Menu(Dashboard* dashboard_, Level* level_, SoundManager* sound_)
    : sound(sound_), dashboard(dashboard_), level(level_) {
    Spritesheet sheet("./img/title_screen.png");
    if (sheet.loaded) {
        menuBanner = sheet.imageAt(0, 60, 2, true, false, {255, 0, 220, 255}, true, 180, 88, RED);
        menuDot = sheet.imageAt(0, 150, 2, true, false, {255, 0, 220, 255}, true, 16, 16, WHITE);
        menuDot2 = sheet.imageAt(20, 150, 2, true, false, {255, 0, 220, 255}, true, 16, 16, GRAY);
    } else {
        menuBanner = {};
        menuDot = Spritesheet::makeSolidTexture(16, 16, WHITE);
        menuDot2 = Spritesheet::makeSolidTexture(16, 16, GRAY);
    }
    loadSettings("./settings.json");
}

Menu::~Menu() {
    if (menuBanner.id != 0) UnloadTexture(menuBanner);
    if (menuDot.id != 0) UnloadTexture(menuDot);
    if (menuDot2.id != 0) UnloadTexture(menuDot2);
}

void Menu::reset() {
    start = false;
    inSettings = false;
    inChoosingLevel = false;
    state = 0;
    currSelectedLevel = 1;
    if (dashboard) dashboard->state = "menu";
}

void Menu::update() {
    checkInput();
    if (inChoosingLevel) {
        drawMenuBackground(false);
        drawLevelChooser();
        return;
    }

    drawMenuBackground(true);
    if (dashboard) dashboard->update();

    if (!inSettings) {
        drawMenu();
    } else {
        drawSettings();
    }
}

void Menu::drawDot() const {
    if (state == 0) {
        if (menuDot.id != 0) DrawTexture(menuDot, 145, 273, WHITE);
        if (menuDot2.id != 0) DrawTexture(menuDot2, 145, 313, WHITE);
        if (menuDot2.id != 0) DrawTexture(menuDot2, 145, 353, WHITE);
    } else if (state == 1) {
        if (menuDot.id != 0) DrawTexture(menuDot, 145, 313, WHITE);
        if (menuDot2.id != 0) DrawTexture(menuDot2, 145, 273, WHITE);
        if (menuDot2.id != 0) DrawTexture(menuDot2, 145, 353, WHITE);
    } else if (state == 2) {
        if (menuDot.id != 0) DrawTexture(menuDot, 145, 353, WHITE);
        if (menuDot2.id != 0) DrawTexture(menuDot2, 145, 273, WHITE);
        if (menuDot2.id != 0) DrawTexture(menuDot2, 145, 313, WHITE);
    }
}

void Menu::loadSettings(const std::string& url) {
    std::ifstream f(url);
    if (!f.is_open()) {
        music = true;
        sfx = true;
        if (sound) {
            sound->allowSFX = true;
            sound->playMusic();
        }
        saveSettings(url);
        return;
    }
    try {
        json data;
        f >> data;
        if (data.value("sound", true)) {
            music = true;
            if (sound) sound->playMusic();
        } else {
            music = false;
        }
        if (data.value("sfx", true)) {
            sfx = true;
            if (sound) sound->allowSFX = true;
        } else {
            sfx = false;
            if (sound) sound->allowSFX = false;
        }
    } catch (...) {
        music = true;
        sfx = true;
        if (sound) {
            sound->allowSFX = true;
            sound->playMusic();
        }
        saveSettings(url);
    }
}

void Menu::saveSettings(const std::string& url) const {
    json data = {{"sound", music}, {"sfx", sfx}};
    std::ofstream out(url);
    if (out.is_open()) {
        out << data.dump(2);
    }
}

void Menu::drawMenu() const {
    drawDot();
    if (dashboard) {
        dashboard->drawText("CHOOSE LEVEL", 180.0f, 280.0f, 24);
        dashboard->drawText("SETTINGS", 180.0f, 320.0f, 24);
        dashboard->drawText("EXIT", 180.0f, 360.0f, 24);
    }
}

void Menu::drawMenuBackground(bool withBanner) const {
    if (!level) return;
    auto sky = level->sprites.get("sky");
    auto ground = level->sprites.get("ground");
    auto marioIdle = level->sprites.get("mario_idle");
    auto b1 = level->sprites.get("bush_1");
    auto b2 = level->sprites.get("bush_2");
    auto b3 = level->sprites.get("bush_3");
    auto g1 = level->sprites.get("goomba-1");

    for (int y = 0; y < 13; ++y) {
        for (int x = 0; x < 20; ++x) {
            if (sky && sky->image.id != 0) DrawTexture(sky->image, x * 32, y * 32, WHITE);
        }
    }
    for (int y = 13; y < 15; ++y) {
        for (int x = 0; x < 20; ++x) {
            if (ground && ground->image.id != 0) DrawTexture(ground->image, x * 32, y * 32, WHITE);
        }
    }
    if (withBanner) {
        if (menuBanner.id != 0) {
            DrawTexture(menuBanner, 150, 80, WHITE);
        } else if (dashboard) {
            DrawRectangle(140, 80, 360, 150, {200, 76, 12, 255});
            DrawRectangleLines(140, 80, 360, 150, WHITE);
            dashboard->drawText("SUPER MARIO", 165.0f, 135.0f, 28);
        }
    }
    if (marioIdle && marioIdle->image.id != 0) DrawTexture(marioIdle->image, 2 * 32, 12 * 32, WHITE);
    if (b1 && b1->image.id != 0) DrawTexture(b1->image, 14 * 32, 12 * 32, WHITE);
    if (b2 && b2->image.id != 0) {
        DrawTexture(b2->image, 15 * 32, 12 * 32, WHITE);
        DrawTexture(b2->image, 16 * 32, 12 * 32, WHITE);
        DrawTexture(b2->image, 17 * 32, 12 * 32, WHITE);
    }
    if (b3 && b3->image.id != 0) DrawTexture(b3->image, 18 * 32, 12 * 32, WHITE);
    if (g1 && g1->image.id != 0) DrawTexture(g1->image, static_cast<int>(18.5f * 32.0f), 12 * 32, WHITE);
}

void Menu::drawSettings() const {
    drawDot();
    if (dashboard) {
        dashboard->drawText("MUSIC", 180.0f, 280.0f, 24);
        dashboard->drawText(music ? "ON" : "OFF", 340.0f, 280.0f, 24);
        dashboard->drawText("SFX", 180.0f, 320.0f, 24);
        dashboard->drawText(sfx ? "ON" : "OFF", 340.0f, 320.0f, 24);
        dashboard->drawText("BACK", 180.0f, 360.0f, 24);
    }
}

void Menu::chooseLevel() {
    drawMenuBackground(false);
    inChoosingLevel = true;
    levelNames = loadLevelNames();
    drawLevelChooser();
}

void Menu::drawBorder(int x, int y, int width, int height, Color color, int thickness) const {
    DrawRectangle(x, y, width, thickness, color);
    DrawRectangle(x, y + height, width, thickness, color);
    DrawRectangle(x, y, thickness, height, color);
    DrawRectangle(x + width, y, thickness, height + thickness, color);
}

void Menu::drawLevelChooser() {
    int j = 0;
    int offset = 75;
    int textOffset = 90;
    if (levelNames.empty()) {
        levelNames = loadLevelNames();
    }
    const auto& names = levelNames;
    for (int i = 0; i < static_cast<int>(names.size()); ++i) {
        Color color = (currSelectedLevel == i + 1) ? WHITE : Color{150, 150, 150, 255};
        if (i < 3) {
            if (dashboard) dashboard->drawText(names[i], static_cast<float>(175 * i + textOffset), 100.0f, 12);
            drawBorder(175 * i + offset, 55, 125, 75, color, 5);
        } else {
            if (dashboard) dashboard->drawText(names[i], static_cast<float>(175 * j + textOffset), 250.0f, 12);
            drawBorder(175 * j + offset, 210, 125, 75, color, 5);
            j += 1;
        }
    }
}

std::vector<std::string> Menu::loadLevelNames() {
    std::vector<std::string> res;
    if (fs::exists("./levels") && fs::is_directory("./levels")) {
        for (const auto& entry : fs::directory_iterator("./levels")) {
            if (entry.is_regular_file() && entry.path().extension() == ".json") {
                res.push_back(entry.path().stem().string());
            }
        }
    }
    std::sort(res.begin(), res.end());
    levelCount = static_cast<int>(res.size());
    return res;
}

void Menu::checkInput() {
    if (IsKeyPressed(KEY_ESCAPE)) {
        if (inChoosingLevel || inSettings) {
            inChoosingLevel = false;
            inSettings = false;
            state = 0;
            currSelectedLevel = 1;
        } else {
            quitGame = true;
        }
    } else if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_K)) {
        if (inChoosingLevel) {
            if (currSelectedLevel > 3) {
                currSelectedLevel -= 3;
            }
        } else if (state > 0) {
            state -= 1;
        }
    } else if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_J)) {
        if (inChoosingLevel) {
            if (currSelectedLevel + 3 <= levelCount) {
                currSelectedLevel += 3;
            }
        } else if (state < 2) {
            state += 1;
        }
    } else if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_H)) {
        if (inChoosingLevel && currSelectedLevel > 1) {
            currSelectedLevel -= 1;
        }
    } else if (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_L)) {
        if (inChoosingLevel && currSelectedLevel < levelCount) {
            currSelectedLevel += 1;
        }
    } else if (IsKeyPressed(KEY_ENTER)) {
        if (inChoosingLevel) {
            if (currSelectedLevel >= 1 && currSelectedLevel <= static_cast<int>(levelNames.size())) {
                inChoosingLevel = false;
                if (dashboard) {
                    dashboard->state = "start";
                    dashboard->time = 0;
                }
                const std::string& chosen = levelNames[currSelectedLevel - 1];
                if (level) level->loadLevel(chosen);
                auto pos = chosen.find("Level");
                if (dashboard) {
                    dashboard->levelName = (pos != std::string::npos) ? chosen.substr(pos + 5) : chosen;
                }
                start = true;
            }
            return;
        }
        if (!inSettings) {
            if (state == 0) {
                chooseLevel();
            } else if (state == 1) {
                inSettings = true;
                state = 0;
            } else if (state == 2) {
                quitGame = true;
            }
        } else {
            if (state == 0) {
                if (music) {
                    if (sound) sound->stopMusic();
                    music = false;
                } else {
                    if (sound) sound->playMusic();
                    music = true;
                }
                saveSettings("./settings.json");
            } else if (state == 1) {
                if (sfx) {
                    if (sound) sound->allowSFX = false;
                    sfx = false;
                } else {
                    if (sound) sound->allowSFX = true;
                    sfx = true;
                }
                saveSettings("./settings.json");
            } else if (state == 2) {
                inSettings = false;
                state = 0;
            }
        }
    }
}
