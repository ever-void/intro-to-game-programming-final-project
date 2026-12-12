#pragma once

class Object {
    public:
        float x{}, y{}, angle{};
        virtual ~Object() = default;
        virtual void update() = 0;
        virtual void draw() = 0;
};
