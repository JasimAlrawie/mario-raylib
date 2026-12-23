#include "classes/Sound.hpp"
#include <iostream>

static std::string resolveAudioPath(const std::string& path) {
    if (FileExists(path.c_str())) return path;
    if (path.rfind("./", 0) == 0) {
        std::string stripped = path.substr(2);
        if (FileExists(stripped.c_str())) return stripped;
    }
    return path;
}

Sound SoundManager::tryLoadSound(const std::string& path) {
    std::string resolved = resolveAudioPath(path);
    if (FileExists(resolved.c_str())) {
        Sound s = LoadSound(resolved.c_str());
        SetSoundVolume(s, 0.5f);
        return s;
    }
    std::cerr << "[Warning] Missing SFX file: " << path << std::endl;
    return {};
}

SoundManager::SoundManager() {
    std::string themePath = resolveAudioPath("./sfx/main_theme.ogg");
    if (FileExists(themePath.c_str())) {
        soundtrack = LoadMusicStream(themePath.c_str());
        soundtrack.looping = true;
        SetMusicVolume(soundtrack, 0.35f);
        musicLoaded = true;
    } else {
        std::cerr << "[Warning] Missing music file: ./sfx/main_theme.ogg" << std::endl;
    }

    std::string deathPath = resolveAudioPath("./sfx/death.wav");
    if (FileExists(deathPath.c_str())) {
        death = LoadMusicStream(deathPath.c_str());
        death.looping = false;
        SetMusicVolume(death, 0.5f);
        deathLoaded = true;
    } else {
        std::cerr << "[Warning] Missing death sound file: ./sfx/death.wav" << std::endl;
    }

    coin = tryLoadSound("./sfx/coin.ogg");
    bump = tryLoadSound("./sfx/bump.ogg");
    stomp = tryLoadSound("./sfx/stomp.ogg");
    jump = tryLoadSound("./sfx/small_jump.ogg");
    kick = tryLoadSound("./sfx/kick.ogg");
    brick_bump = tryLoadSound("./sfx/brick-bump.ogg");
    powerup = tryLoadSound("./sfx/powerup.ogg");
    powerup_appear = tryLoadSound("./sfx/powerup_appears.ogg");
    pipe = tryLoadSound("./sfx/pipe.ogg");
}

SoundManager::~SoundManager() {
    auto unloadIf = [](Sound& s) {
        if (s.frameCount > 0) UnloadSound(s);
    };
    unloadIf(coin);
    unloadIf(bump);
    unloadIf(stomp);
    unloadIf(jump);
    unloadIf(kick);
    unloadIf(brick_bump);
    unloadIf(powerup);
    unloadIf(powerup_appear);
    unloadIf(pipe);
    if (musicLoaded) UnloadMusicStream(soundtrack);
    if (deathLoaded) UnloadMusicStream(death);
}

void SoundManager::playSFX(const Sound& sfx) const {
    if (allowSFX && sfx.frameCount > 0) {
        PlaySound(sfx);
    }
}

void SoundManager::playMusic() {
    if (musicLoaded) {
        StopMusicStream(soundtrack);
        PlayMusicStream(soundtrack);
    }
}

void SoundManager::stopMusic() {
    if (musicLoaded) {
        StopMusicStream(soundtrack);
    }
}

void SoundManager::playDeath() {
    stopMusic();
    if (deathLoaded) {
        StopMusicStream(death);
        PlayMusicStream(death);
    }
}

void SoundManager::updateMusic() {
    if (musicLoaded && IsMusicStreamPlaying(soundtrack)) {
        UpdateMusicStream(soundtrack);
    }
    if (deathLoaded && IsMusicStreamPlaying(death)) {
        UpdateMusicStream(death);
    }
}

bool SoundManager::isDeathPlaying() const {
    if (!deathLoaded) return false;
    return IsMusicStreamPlaying(death);
}
