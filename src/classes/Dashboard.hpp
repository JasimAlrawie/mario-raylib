#pragma once

#include <string>
#include "classes/Font.hpp"

class Dashboard : public FontRenderer {
public:
    std::string state = "menu";
    std::string levelName = "";
    int points = 0;
    int coins = 0;
    int ticks = 0;
    int time = 0;
    bool showAK = false;
    int akAmmo = 30;
    bool akReloading = false;

    Dashboard(const std::string& filePath, int size);

    void update();
    void drawText(const std::string& text, float x, float y, int size) const;
    std::string coinString() const;
    std::string pointString() const;
    std::string timeString() const;
};
