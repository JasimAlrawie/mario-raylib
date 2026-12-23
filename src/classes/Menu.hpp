#pragma once

#include <raylib.h>
#include <string>
#include <vector>

class Dashboard;
class Level;
class SoundManager;

class Menu {
public:
    SoundManager* sound = nullptr;
    Dashboard* dashboard = nullptr;
    Level* level = nullptr;

    bool start = false;
    bool quitGame = false;
    bool inSettings = false;
    int state = 0;
    bool music = true;
    bool sfx = true;
    int currSelectedLevel = 1;
    std::vector<std::string> levelNames;
    bool inChoosingLevel = false;
    int levelCount = 0;

    Texture2D menuBanner{};
    Texture2D menuDot{};
    Texture2D menuDot2{};

    Menu(Dashboard* dashboard_, Level* level_, SoundManager* sound_);
    ~Menu();

    void update();
    void drawDot() const;
    void loadSettings(const std::string& url);
    void saveSettings(const std::string& url) const;
    void drawMenu() const;
    void drawMenuBackground(bool withBanner = true) const;
    void drawSettings() const;
    void chooseLevel();
    void drawBorder(int x, int y, int width, int height, Color color, int thickness) const;
    void drawLevelChooser();
    std::vector<std::string> loadLevelNames();
    void checkInput();
    void reset();
};
