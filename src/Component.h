#pragma once

class GameObject;

class Component {
    private:
        GameObject& parentObject;

    public:
        explicit Component(GameObject& parent) : parentObject(parent) {

        }

        virtual ~Component() = default;
        virtual void update() = 0;
        virtual void draw() = 0;

        GameObject& Parent() {
            return parentObject;
        }

        GameObject& Parent() {
            return parentObject;
        }
};