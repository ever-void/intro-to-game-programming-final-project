#pragma once
#include <SDL.h>
#include <string>
#include <unordered_map>

class AssetManager {
    public:
        explicit AssetManager(SDL_Renderer* r) : renderer(r) {}
        ~AssetManager();

        AssetManager(const AssetManager&) = delete;
        AssetManager& operator=(const AssetManager&) = delete;

        void loadFromJson(const std::string& path);
        SDL_Texture* getTexture(const std::string& name) const;

    private:
        SDL_Renderer* renderer {};
        std::unordered_map<std::string, SDL_Texture*> textures;
};