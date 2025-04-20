/*
** EPITECH PROJECT, 2025
** Jetpack
** File description:
** CoinGraphic
*/

#ifndef COIN_GRAPHIC_HPP_
#define COIN_GRAPHIC_HPP_

#include <SFML/Graphics.hpp>

class CoinGraphic {
public:
    CoinGraphic();
    ~CoinGraphic();

    void update(float deltaTime);
    void draw(sf::RenderWindow &window, float x, float y);

private:
    sf::Texture _texture;
    sf::Sprite _sprite;
    int _currentFrame;
    float _animationTime;
    float _frameDuration;
    int _frameCount;
    int _frameWidth;
};

#endif // COIN_GRAPHIC_HPP_
