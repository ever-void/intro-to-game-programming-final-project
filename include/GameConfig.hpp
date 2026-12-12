#ifndef GAME_CONFIG_HPP
#define GAME_CONFIG_HPP
 
#include <string>
#include <vector>
 
struct GameConfig
{
    std::string title;
    int width;
    int height;
    bool fullscreen;
 
    std::string playerName;
    double playerSpeed;
    int playerLives;
 
    std::vector<std::string> levels;
};
 
GameConfig loadGameConfig(const std::string& filename);
void printGameConfig(const GameConfig& config);
 
#endif