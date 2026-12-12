#pragma once

#include "Object.h"
#include <memory>
#include <yaml-cpp/yaml.h>
#include "Library.h"
#include "AssetManager.h"
#include "View.h"
#include "GameObject.h"
#include <string>
#include <SDL.h>
#include <vector>
#include <box2d/box2d.h>

// class Enemy : public Object
// {
// public:
//     int health{};

//     void update() override;
//     void draw() override;

//     static std::unique_ptr<Object> create(const YAML::Node& yamlNode);
// };