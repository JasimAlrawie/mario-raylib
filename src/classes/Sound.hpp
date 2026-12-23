#pragma once

#include <raylib.h>
#include <string>

class SoundManager {
public:
    bool allowSFX = true;
    bool musicLoaded = false;
    bool deathLoaded = false;

    Music soundtrack{};
    Music death{};

    Sound coin{};
    Sound bump{};
    Sound stomp{};
    Sound jump{};
    Sound kick{};
    Sound brick_bump{};
    Sound powerup{};
    Sound powerup_appear{};
    Sound pipe{};

    SoundManager();
    ~SoundManager();

    void playSFX(const Sound& sfx) const;
    void playMusic();
    void stopMusic();
    void playDeath();
    void updateMusic();
    bool isDeathPlaying() const;

private:
    static Sound tryLoadSound(const std::string& path);
};
