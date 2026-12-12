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
            float x = 0.0f, 
            float y = 0.0f, 
            float angle = 0.0f,
            b2BodyType type = b2_dynamicBody,
            float width = 45.0f,
            float height = 45.0f
        );

        ~BodyComponent() override;
        BodyComponent(const BodyComponent&) = delete;
        BodyComponent& operator=(const BodyComponent&) = delete;

        void update() override;
        void draw() override;

        void syncFromPhysics();
        void applyForce(float forceX, float forceY);
        void setVelocity(float velocityX, float velocityY);
        void setAngularVelocity(float radiansPerSecond);

        b2Body* getBody() const {
            return body;
        }
        float getWidth() const {
            return width;
        }
        float getHeight() const {
            return height;
        }

        private:
            b2World* world{};
            b2Body* body{};
            float width{};
            float height{};

            static constexpr float PIXELS_PER_METER = 50.0f;


};