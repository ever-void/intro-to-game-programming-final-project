#pragma once
#include "Component.h"
#include <string>

class IngredientComponent : public Component {
    public:
        std::string type;
        bool deposited = false;
        bool carried = false;
        bool dropped = false;

        IngredientComponent(GameObject& parent, const std::string& ingredientType);

        void update() override;
        void draw() override;
};