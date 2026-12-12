#pragma once
#include "Component.h"
#include <functional>

class PatrolBehaviorComponent : public Component {
    
    private:
        float direction = 1.0f;
    
    public:
        PatrolBehaviorComponent(GameObject& parent);

        void update() override;
        void draw() override;
};

class AttackBehaviorComponent : public Component {
    private:
        std::function<void(float, float, float, float)> spawnProjectile;

    public:
        AttackBehaviorComponent(GameObject& parent, std::function<void(float, float, float, float)> spawnProjectile);

        void update() override;
        void draw() override;
};