#pragma once

#include "Component.h"

#include <memory>
#include <vector>
#include <utility>

class GameObject {
    private:
        std::vector<std::unique_ptr<Component>> components;

    public:
        template<typename T, typename... Args>
        T& add(Args&&... args) {
            auto component = std::make_unique<T>(*this, std::forward<Args>(args)...);
            T* ptr = component.get();
            components.push_back(std::move(component));
            return *ptr;
        }

        template<typename T>
        T* get() {
            for (auto& component : components) {
                if (auto* result = dynamic_cast<T*>(component.get())) {
                    return result;
                }
            }
            return nullptr;
            }

            void update() {
                for (auto& component : components) {
                    component->update();
                }
            }

            void draw() {
                for (auto& component : components) {
                    component->draw();
                }
            }
        

    };