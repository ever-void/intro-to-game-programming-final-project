#pragma once

#include "GameObject.h"
#include <memory>
#include <map>
#include <functional>
#include <yaml-cpp/yaml.h>
#include <SDL.h>
#include <string>
#include "AssetManager.h"
#include <box2d/box2d.h>


using spawnFunction = std::function<void(float, float, float, float)>;

using createFunction = std::function<std::unique_ptr<GameObject>(
    const YAML::Node&, 
    SDL_Renderer*, 
    AssetManager&, 
    spawnFunction,
    b2World&
)>;

class Library {
    public:
    std::map<std::string, createFunction> map;    
    
    explicit Library(AssetManager& assetManager);
};