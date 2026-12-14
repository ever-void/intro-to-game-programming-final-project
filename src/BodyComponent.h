#pragma once

#include "Component.h"
#include <box2d/box2d.h>

class BodyComponent : public Component {
    public:
        float x{};
        float y{};

        float vx{};
        float vy{};

        float angle{};

        BodyComponent(
            GameObject& parent, 
            b2World& world,
            float x, 
            float y, 
            float width,
            float height,
            b2BodyType type = b2_dynamicBody,
            float density = 1.0f,
            bool sensor = false
        );

        ~BodyComponent() override;
        BodyComponent(const BodyComponent&) = delete;
        BodyComponent& operator=(const BodyComponent&) = delete;

        void update() override;
        void draw() override {};

        void syncFromPhysics();
        void setVelocity(float pxPerSecondX, float pxPerSecondY);

        b2Body* getBody() const {
            return body;
        }
        float getWidth() const {
            return width;
        }
        float getHeight() const {
            return height;
        }

        void setType(b2BodyType type);

        private:
            b2World* world{};
            b2Body* body{};
            float width{};
            float height{};

            static constexpr float PIXELS_PER_METER = 50.0f;


};