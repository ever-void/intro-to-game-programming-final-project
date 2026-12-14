#pragma once

#include "Component.h"

class ControllerComponent : public Component {
    private:
        float speed{};
    
    public:
        ControllerComponent(GameObject& parent, float speed);

        void update() override;
        void draw() override {};
};