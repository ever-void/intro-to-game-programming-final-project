#pragma once

#include "Object.h"
#include <memory>
#include <yaml-cpp/yaml.h>

class Player : public Object {
    public:
        void update() override;
        void draw() override;

        static std::unique_ptr<Object> create(const YAML::Node& yamlNode);
};