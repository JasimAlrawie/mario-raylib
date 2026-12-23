#include "classes/Dashboard.hpp"
#include <cstdio>

Dashboard::Dashboard(const std::string& filePath, int size)
    : FontRenderer(filePath, size) {}

void Dashboard::update() {
    drawText("MARIO", 50.0f, 20.0f, 15);
    drawText(pointString(), 50.0f, 37.0f, 15);

    drawText("@x" + coinString(), 225.0f, 37.0f, 15);

    drawText("WORLD", 380.0f, 20.0f, 15);
    drawText(levelName, 395.0f, 37.0f, 15);

    drawText("TIME", 520.0f, 20.0f, 15);
    if (state != "menu") {
        drawText(timeString(), 535.0f, 37.0f, 15);
        if (showAK) {
            std::string akText = akReloading ? "AK:RLD" : ("AK:" + std::to_string(akAmmo));
            drawText(akText, 225.0f, 20.0f, 15);
        }
        ticks += 1;
        if (ticks == 60) {
            ticks = 0;
            time += 1;
        }
    }
}

void Dashboard::drawText(const std::string& text, float x, float y, int size) const {
    for (char c : text) {
        drawChar(c, x, y, size);
        if (c == ' ') {
            x += static_cast<float>(size / 2);
        } else {
            x += static_cast<float>(size);
        }
    }
}

std::string Dashboard::coinString() const {
    char buf[16];
    std::snprintf(buf, sizeof(buf), "%02d", coins);
    return std::string(buf);
}

std::string Dashboard::pointString() const {
    char buf[16];
    std::snprintf(buf, sizeof(buf), "%06d", points);
    return std::string(buf);
}

std::string Dashboard::timeString() const {
    char buf[16];
    std::snprintf(buf, sizeof(buf), "%03d", time);
    return std::string(buf);
}
