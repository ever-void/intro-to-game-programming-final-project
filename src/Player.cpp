#include "Player.h"
#include <iostream>

void Player::update() {
    std::cout << "Player update" << std::endl;
}

void Player::draw() {
    std::cout << "Player draw" << std::endl;
}

std::unique_ptr<Object> Player::create(const YAML::Node& yamlNode) {
    auto player = std::make_unique<Player>();

    player->x = yamlNode["Body"]["x"].as<float>();
    player->y = yamlNode["Body"]["y"].as<float>();
    player->angle = yamlNode["Body"]["angle"].as<float>();

    return player;
}