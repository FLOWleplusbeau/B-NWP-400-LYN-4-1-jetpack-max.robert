/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** Player
*/

#include "PlayerGraphic.hpp"
#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System/Vector2.hpp>
#include <memory>
#include <iostream>

PlayerGraphic::PlayerGraphic()  {
    if (!_texture.loadFromFile(SPSHEET_PATH)) {
        throw std::runtime_error("Failed to load player texture");
    }
    _sprite.setTexture(_texture);
    _sprite.setTextureRect(sf::IntRect(0, 0, 32, 32));
    _sprite.setScale(2.0f, 2.0f);
    _sprite.setColor(sf::Color(255, 255, 255));
};
PlayerGraphic::~PlayerGraphic() {};

void PlayerGraphic::update(std::shared_ptr<PlayerState> pState)
{
    if (!pState) {
        return;
    }

    float x = pState->getPositionX();
    float y = pState->getPositionY();
    sf::Vector2<float> position(x, y);
    std::cout << "Player position: " << position.x << ", " << position.y << std::endl;
    _sprite.setPosition(position);
}

void PlayerGraphic::draw(sf::RenderWindow &window)
{
    window.draw(_sprite);
}