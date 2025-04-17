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

PlayerGraphic::PlayerGraphic()  {
    sf::Vector2<float> size(30.0, 30.0);
    _rect.setSize(size);
    _rect.setFillColor(sf::Color::Green);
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
    _rect.setPosition(position);
}

void PlayerGraphic::draw(sf::RenderWindow &window)
{
    window.draw(_rect);
}