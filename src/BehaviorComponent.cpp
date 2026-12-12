#include "BehaviorComponent.h"
#include "GameObject.h"
#include "BodyComponent.h"
#include "Input.h"
#include "Engine.h"
#include <cmath>
#include <utility>

namespace {
    constexpr float PI = 3.14159265358979323846f;
}

PatrolBehaviorComponent::PatrolBehaviorComponent(
    GameObject& parent
)
    : Component(parent) {
}

void PatrolBehaviorComponent::update() {
    BodyComponent* body = Parent().get<BodyComponent>();

    if (!body) {
        return;
    }

    if (body->x >= 500.0f) {
        direction = -1.0f;
    }
    else if (body->x <= 200.0f) {
        direction = 1.0f;
    }

    body->vx = direction * 120.0f;
    body->vy = 0.0f;
}

void PatrolBehaviorComponent::draw() {
}

AttackBehaviorComponent::AttackBehaviorComponent(
    GameObject& parent,
    std::function<void(float, float, float, float)> spawnProjectile
)
    : Component(parent),
      spawnProjectile(std::move(spawnProjectile)) {
}

void AttackBehaviorComponent::update() {
    if (!Input::justPressed(SDL_SCANCODE_SPACE)) {
        return;
    }

    BodyComponent* body = Parent().get<BodyComponent>();

    if (!body || !spawnProjectile) {
        return;
    }

    float radians = body->angle * PI / 180.0f;

    float vx = std::cos(radians) * 480.0f;
    float vy = std::sin(radians) * 480.0f;

    spawnProjectile(body->x, body->y, vx, vy);
}

void AttackBehaviorComponent::draw() {
}