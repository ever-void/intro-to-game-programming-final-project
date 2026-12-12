#include "Enemy.h"


#include <iostream>

void Enemy::update()
{
    std::cout << "Enemy update\n";
}

void Enemy::draw()
{
    std::cout << "Enemy draw\n";
}

std::unique_ptr<Object> Enemy::create(const YAML::Node& yamlNode)
{
    auto enemy = std::make_unique<Enemy>();

    enemy->x = yamlNode["Body"]["x"].as<float>();
    enemy->y = yamlNode["Body"]["y"].as<float>();
    enemy->angle = yamlNode["Body"]["angle"].as<float>();
    enemy->health = yamlNode["Body"]["health"].as<int>();

    return enemy;
}