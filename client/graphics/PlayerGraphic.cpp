/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** Player
*/

#include "PlayerGraphic.hpp"
#include "../../common/state/PlayerState.hpp"
#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System/Vector2.hpp>
#include <memory>

PlayerGraphic::PlayerGraphic() {
    if (!_texture.loadFromFile(SPSHEET_PATH)) {
        throw std::runtime_error("Failed to load player texture");
    }
    _sprite.setTexture(_texture);
    _sprite.setTextureRect(sf::IntRect(0, 0, P_WIDTH, P_HEIGHT));
    _sprite.setScale(P_SCALE, P_SCALE);
    _sprite.setColor(sf::Color(255, 255, 255, 255));
    _ready = false;
}

PlayerGraphic::~PlayerGraphic() {};

void PlayerGraphic::update(std::shared_ptr<PlayerState> pState, float deltaTime)
{
    if (!pState)
        return;
    float x = static_cast<float>(pState->getPositionX());
    float y = static_cast<float>(pState->getPositionY());

    _sprite.setPosition(x, y);
    static float timer = 0.0f;
    static int currentFrame = 0;
    static int animationRow = 0;
    PlayerState::State state = pState->getState();
    switch (state) {
        case PlayerState::JETPACK:
            animationRow = 1;
            break;
        case PlayerState::STUNED:
            animationRow = 3;
            break;
        case PlayerState::DEAD:
            animationRow = 5;
            break;
        default:
            animationRow = 0;
            break;
    }
    timer += deltaTime;
    if (timer >= 0.15f) {
        timer = 0.0f;
        currentFrame = (currentFrame + 1) % 4;
    }
    _sprite.setTextureRect(sf::IntRect(
        currentFrame * P_WIDTH,
        animationRow * P_HEIGHT,
        P_WIDTH, P_HEIGHT
    ));
    _ready = pState->isReady();
    _nbCoins = pState->getCoins();
}

void PlayerGraphic::draw(sf::RenderWindow &window, bool debug)
{
        if (debug) {
            sf::RectangleShape outline;
            sf::FloatRect bounds = _sprite.getGlobalBounds();
            outline.setSize(sf::Vector2f(bounds.width, bounds.height));
            outline.setPosition(bounds.left, bounds.top);
            outline.setFillColor(sf::Color::Transparent);
            outline.setOutlineColor(sf::Color::Red);
            outline.setOutlineThickness(2);
            window.draw(outline);
        }
        window.draw(_sprite);
}

bool PlayerGraphic::isReady() const
{
    return _ready;
}

int PlayerGraphic::getCoins() const
{
    return _nbCoins;
}