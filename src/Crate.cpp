#include "Crate.h"
#include <iostream> 

void Crate::update() {
    std::cout << "Crate update" << std::endl;
}

void Crate::draw() {
    std::cout << "Crate draw" << std::endl;
}

std::unique_ptr<Object> Crate::create(const YAML::Node& yamlNode) {
    auto crate = std::make_unique<Crate>();

    crate->x = yamlNode["Body"]["x"].as<float>();
    crate->y = yamlNode["Body"]["y"].as<float>();
    crate->angle = yamlNode["Body"]["angle"].as<float>();
    
    return crate;
}