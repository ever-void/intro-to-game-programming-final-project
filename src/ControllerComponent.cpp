#include "ControllerComponent.h"
#include "GameObject.h"
#include "BodyComponent.h"
#include "Input.h"
#include <cmath>

namespace {
    constexpr float PI = 3.14159265358979323846f;
}

ControllerComponent::ControllerComponent(GameObject& parent, float speed) : Component(parent), speed(speed) {

}

void ControllerComponent::update() {
    BodyComponent* body = Parent().get<BodyComponent>();
    if (!body) {
        return;
    }

    float vx = 0;
    float vy = 0;

    if (Input::down(SDL_SCANCODE_W)) {
        vy -= 1.0f;
    }
    if (Input::down(SDL_SCANCODE_S)) {
        vy += 1.0f;
    }
    if (Input::down(SDL_SCANCODE_A)) {
        vx -= 1.0f;
    }
    if (Input::down(SDL_SCANCODE_D)) {
        vx += 1.0f;
    }

    const float length = std::sqrt(vx * vx + vy * vy);
    if (length > 0.0f) {
        vx /= length;
        vy /= length;
        // body -> angle = std::atan2(vy, vx) * 180.0f / PI;
    }

    body->vx = vx * speed;
    body->vy = vy * speed;

}

void ControllerComponent::draw() {

}