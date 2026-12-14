#include "AssetManager.h"

#include <nlohmann/json.hpp>
#include <fstream>
#include <stdexcept>
#include <SDL_image.h>

using json = nlohmann::json;

AssetManager::AssetManager(SDL_Renderer* renderer)
    : renderer(renderer) {}

AssetManager::~AssetManager() {
    for (auto& asset : textures) {
        if (asset.second) {
            SDL_DestroyTexture(asset.second);
        }
    }
}

void AssetManager::loadFromJson(const std::string& jsonPath) {
    std::ifstream file(jsonPath);

    if (!file) {
        throw std::runtime_error(
            "Could not open asset JSON: " + jsonPath
        );
    }

    json config;
    file >> config;

    if (!config.contains("textures") ||
        !config["textures"].is_object()) {
        throw std::runtime_error(
            "Asset JSON must contain a textures object"
        );
    }

    for (auto it = config["textures"].begin();
         it != config["textures"].end(); ++it) {

        const std::string name = it.key();
        const std::string path = it.value().get<std::string>();

        SDL_Texture* texture =
            IMG_LoadTexture(renderer, path.c_str());

        if (!texture) {
            throw std::runtime_error(
                "Could not load texture '" + name +
                "' from " + path + ": " + IMG_GetError()
            );
        }

        SDL_SetTextureBlendMode(
            texture,
            SDL_BLENDMODE_BLEND
        );

        textures[name] = texture;
    }
}

SDL_Texture* AssetManager::getTexture(
    const std::string& assetName
) const {
    auto it = textures.find(assetName);

    if (it == textures.end()) {
        throw std::runtime_error(
            "Unknown texture asset: " + assetName
        );
    }

    return it->second;
}