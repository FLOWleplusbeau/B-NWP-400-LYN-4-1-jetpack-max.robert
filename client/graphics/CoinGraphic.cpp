/*
** EPITECH PROJECT, 2025
** Jetpack
** File description:
** CoinGraphic
*/

#include "CoinGraphic.hpp"
#include <iostream>
#include <algorithm>
#include "../../common/Tile.hpp"

CoinGraphic::CoinGraphic() : _currentFrame(0), _animationTime(0), _frameDuration(0.1f), _frameCount(6)
{
    if (!_texture.loadFromFile("client/assets/coins_sprite_sheet.png")) {
        std::cerr << "Failed to load coin spritesheet" << std::endl;
        return;
    }
    sf::Vector2u texSize = _texture.getSize();
    _frameWidth = texSize.x / _frameCount;
    _sprite.setTexture(_texture);
    _sprite.setTextureRect(sf::IntRect(0, 0, _frameWidth, texSize.y));
    _sprite.setOrigin(_frameWidth / 2.0f, texSize.y / 2.0f);
    float scale = static_cast<float>(TILE_SIZE) / std::max(static_cast<unsigned int>(_frameWidth), texSize.y);
    _sprite.setScale(scale, scale);
}

CoinGraphic::~CoinGraphic() {}

void CoinGraphic::update(float deltaTime)
{
    _animationTime += deltaTime;
    if (_animationTime >= _frameDuration) {
        _animationTime -= _frameDuration;
        _currentFrame = (_currentFrame + 1) % _frameCount;
        _sprite.setTextureRect(sf::IntRect(
            _currentFrame * _frameWidth,
            0,
            _frameWidth,
            _texture.getSize().y
        ));
    }
}

void CoinGraphic::draw(sf::RenderWindow &window, float x, float y)
{
    _sprite.setPosition(x, y);
    window.draw(_sprite);
}
