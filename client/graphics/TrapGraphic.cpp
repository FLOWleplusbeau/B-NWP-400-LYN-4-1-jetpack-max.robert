/*
** EPITECH PROJECT, 2025
** Jetpack
** File description:
** TrapGraphic
*/

#include "TrapGraphic.hpp"
#include <iostream>
#include "../../common/Tile.hpp"

TrapGraphic::TrapGraphic() : _currentFrame(0), _animationTime(0), _frameDuration(0.1f), _frameCount(4)
{
    if (!_texture.loadFromFile("client/assets/zapper_sprite_sheet.png")) {
        std::cerr << "Failed to load trap spritesheet" << std::endl;
        return;
    }
    sf::Vector2u texSize = _texture.getSize();
    _frameWidth = texSize.x / _frameCount;
    _sprite.setTexture(_texture);
    _sprite.setTextureRect(sf::IntRect(0, 0, _frameWidth, texSize.y));
    _sprite.setOrigin(_frameWidth / 2.0f, texSize.y / 2.0f);
}

TrapGraphic::~TrapGraphic() {}

void TrapGraphic::update(float deltaTime)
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

void TrapGraphic::draw(sf::RenderWindow &window, float x, float y, TrapOrientation orientation, int length)
{
    const float tileSize = static_cast<float>(TILE_SIZE);

    if (orientation == HORIZONTAL) {
        float centerX = x;
        float centerY = y;
        _sprite.setRotation(90);
        float scaleX = tileSize / _texture.getSize().y;
        float scaleY = (tileSize * length) / _frameWidth;
        _sprite.setScale(scaleX, scaleY);
        _sprite.setPosition(centerX, centerY);
    } else {
        float centerX = x;
        float centerY = y;
        _sprite.setRotation(0);
        float scaleX = (tileSize) / _frameWidth;
        float scaleY = (tileSize * length) / _texture.getSize().y;
        _sprite.setScale(scaleX, scaleY);
        _sprite.setPosition(centerX, centerY);
    }
    window.draw(_sprite);
}
