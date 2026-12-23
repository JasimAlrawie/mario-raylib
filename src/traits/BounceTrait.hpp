#pragma once

class EntityBase;

class BounceTrait {
public:
    float vel = 5.0f;
    bool jump = false;
    EntityBase* entity = nullptr;

    BounceTrait() = default;
    explicit BounceTrait(EntityBase* entity_);

    void update();
    void reset();
};
