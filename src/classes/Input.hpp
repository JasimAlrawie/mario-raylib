#pragma once

class Mario;

class Input {
public:
    Mario* entity = nullptr;

    Input() = default;
    explicit Input(Mario* entity_);

    void checkForInput();
    void checkForKeyboardInput();
    void checkForMouseInput();
    void checkForQuitAndRestartInputEvents();
};
