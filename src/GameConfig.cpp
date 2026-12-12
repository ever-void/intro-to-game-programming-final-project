#include "GameConfig.hpp"
 
#include <iostream>
#include <yaml-cpp/yaml.h>
 
GameConfig loadGameConfig(const std::string& filename)
{
    const YAML::Node root = YAML::LoadFile(filename);
 
    const YAML::Node game = root["game"];
    const YAML::Node player = root["player"];
    const YAML::Node levels = root["levels"];
 
    GameConfig config;
 
    config.title = game["title"].as<std::string>();
    config.width = game["width"].as<int>();
    config.height = game["height"].as<int>();
    config.fullscreen = game["fullscreen"].as<bool>();
 
    config.playerName = player["name"].as<std::string>();
    config.playerSpeed = player["speed"].as<double>();
    config.playerLives = player["lives"].as<int>();
 
    for (const YAML::Node& level : levels)
    {
        config.levels.push_back(level.as<std::string>());
    }
 
    return config;
}
 
void printGameConfig(const GameConfig& config)
{
    std::cout << "Game: " << config.title << '\n';
    std::cout << "Resolution: "
              << config.width << " x " << config.height << '\n';
 
    std::cout << "Fullscreen: "
              << (config.fullscreen ? "yes" : "no") << '\n';
 
    std::cout << "\nPlayer\n";
    std::cout << "  Name: " << config.playerName << '\n';
    std::cout << "  Speed: " << config.playerSpeed << '\n';
    std::cout << "  Lives: " << config.playerLives << '\n';
 
    std::cout << "\nLevels\n";
 
    for (const std::string& level : config.levels)
    {
        std::cout << "  - " << level << '\n';
    }
}