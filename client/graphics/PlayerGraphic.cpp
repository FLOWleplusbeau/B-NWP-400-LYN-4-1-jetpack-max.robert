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

PlayerGraphic::PlayerGraphic() {
    if (!_texture.loadFromFile(SPSHEET_PATH)) {
        throw std::runtime_error("Failed to load player texture");
    }
    _sprite.setTexture(_texture);
    _sprite.setTextureRect(sf::IntRect(0, 0, 134, 133));
    _sprite.setOrigin(134/2.0f, 133/2.0f);
    _sprite.setScale(0.5f, 0.5f);
    _sprite.setColor(sf::Color(255, 255, 255, 255));
}

PlayerGraphic::~PlayerGraphic() {};

void PlayerGraphic::update(std::shared_ptr<PlayerState> pState)
{
    if (!pState)
        return;
    float x = static_cast<float>(pState->getPositionX());
    float y = static_cast<float>(pState->getPositionY());

    x = 200.0f;
    _sprite.setPosition(x, y);
    static float timer = 0.0f;
    static int currentFrame = 0;
    static int animationRow = 0;
    timer += 0.016f; // 60 FPS
    if (timer >= 0.15f) {
        timer = 0.0f;
        currentFrame = (currentFrame + 1) % 4;
        _sprite.setTextureRect(sf::IntRect(
            currentFrame * 134,
            animationRow * 133,
            134, 133
        ));
    }
    if (pState->getSpeed() < 0) {
        animationRow = 1;
    } else if (pState->getSpeed() > 0) {
        animationRow = 0;
    }
}

void PlayerGraphic::draw(sf::RenderWindow &window)
{
        // HITBOX :
        sf::RectangleShape outline;
        sf::FloatRect bounds = _sprite.getGlobalBounds();
        outline.setSize(sf::Vector2f(bounds.width, bounds.height));
        outline.setPosition(bounds.left, bounds.top);
        outline.setFillColor(sf::Color::Transparent);
        outline.setOutlineColor(sf::Color::Red);
        outline.setOutlineThickness(2);
        // FIN HITBOX !
        window.draw(outline);
        window.draw(_sprite);
}