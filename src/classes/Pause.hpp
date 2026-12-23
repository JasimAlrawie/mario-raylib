#pragma once

#include <raylib.h>

class Mario;
class Dashboard;

class Pause {
public:
    Mario* entity = nullptr;
    Dashboard* dashboard = nullptr;
    RenderTexture2D* screenTarget = nullptr;
    int state = 0;

    Texture2D pauseBg{};
    Texture2D dot{};
    Texture2D grayDot{};

    Pause(Mario* entity_, Dashboard* dashboard_, RenderTexture2D* screenTarget_);
    ~Pause();

    void update();
    void drawDot() const;
    void checkInput();
    void createBackgroundBlur();
};
