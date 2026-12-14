#include "BodyComponent.h"
#include "Engine.h"
#include "GameObject.h"
#include <cmath>
#include <cstdint>
#include <box2d/box2d.h>

namespace {
    constexpr float PI = 3.14159265358979323846f;
    constexpr float PIXELS_PER_METER = 50.0f;
}


BodyComponent::BodyComponent(
    GameObject& parent, 
    b2World& world,
    float startX,
    float startY,
    float bodyWidth,
    float bodyHeight,
    b2BodyType type,
    float density,
    bool sensor
)
    : Component(parent), x(startX), y(startY), world(&world), width(bodyWidth), height(bodyHeight) {
        b2BodyDef bodyDefinition;
        bodyDefinition.type = type;
        bodyDefinition.position.Set(
            startX / PIXELS_PER_METER, 
            startY / PIXELS_PER_METER
        );

        // bodyDefinition.angle = startAngle * PI / 180.0f;
        body = world -> CreateBody(&bodyDefinition);
        body -> GetUserData().pointer = reinterpret_cast<uintptr_t>(&parent);

        b2PolygonShape shape;
        shape.SetAsBox(
            (bodyWidth / PIXELS_PER_METER) * 0.5f,
            (bodyHeight / PIXELS_PER_METER) * 0.5f
        );

        b2FixtureDef fixtureDefinition;
        fixtureDefinition.shape = &shape;
        fixtureDefinition.isSensor = sensor;
        fixtureDefinition.density = density;
        fixtureDefinition.friction = 0.0f;
        fixtureDefinition.restitution = 0.0f;

        body -> CreateFixture(&fixtureDefinition);
        body -> SetFixedRotation(true);
    }

    BodyComponent::~BodyComponent() {
        if (world && body) {
            world -> DestroyBody(body);
            body = nullptr;
        }
    }

void BodyComponent::update() {
    if (body && body -> GetType() == b2_dynamicBody) {
        body -> SetLinearVelocity({
            vx / PIXELS_PER_METER,
            vy / PIXELS_PER_METER
        });
    }
    
    

    // body -> SetLinearVelocity(b2Vec2(
    //     vx / PIXELS_PER_METER, 
    //     vy / PIXELS_PER_METER
    // ));

    // body -> SetTransform(
    //     body -> GetPosition(),
    //     angle * PI / 180.0f
    // );

    // x += vx * Engine::deltaTime;
    // y += vy * Engine::deltaTime;
}

void BodyComponent::syncFromPhysics() {
    if (!body) {
        return;
    }
    const b2Vec2 position = body -> GetPosition();
    const b2Vec2 velocity = body -> GetLinearVelocity();

    x = position.x * PIXELS_PER_METER;
    y = position.y * PIXELS_PER_METER;

    vx = velocity.x * PIXELS_PER_METER;
    vy = velocity.y * PIXELS_PER_METER;

    angle = body -> GetAngle() * 180.0f / PI;
}

// void BodyComponent::applyForce(float forceX, float forceY) {
//     if (body && body -> GetType() == b2_dynamicBody) {
//         body -> ApplyForceToCenter(b2Vec2(forceX, forceY), true);
//     }
// }

void BodyComponent::setVelocity(float velocityX, float velocityY) {
    if (body && body -> GetType() == b2_dynamicBody) {
        body -> SetLinearVelocity(b2Vec2(
            velocityX / PIXELS_PER_METER, 
            velocityY / PIXELS_PER_METER
        ));
        vx = velocityX;
        vy = velocityY;
    }
}

void BodyComponent::setType(b2BodyType t) {
    if (body) {
        body -> SetType(t);
    }
}

// void BodyComponent::setAngularVelocity(float radiansPerSecond) {
//     if (body && body -> GetType() == b2_dynamicBody) {
//         body -> SetAngularVelocity(radiansPerSecond);
//     }
// }

void BodyComponent::draw() {
}
