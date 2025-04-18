/*
** EPITECH PROJECT, 2025
** Jetpack
** File description:
** TrapGraphic
*/

#ifndef TRAP_GRAPHIC_HPP_
#define TRAP_GRAPHIC_HPP_

#include <SFML/Graphics.hpp>

enum TrapOrientation {
    HORIZONTAL,
    VERTICAL
};

class TrapGraphic {
public:
    TrapGraphic();
    ~TrapGraphic();

    void update(float deltaTime);
    void draw(sf::RenderWindow &window, float x, float y, TrapOrientation orientation, int length);

private:
    sf::Texture _texture;
    sf::Sprite _sprite;
    int _currentFrame;
    float _animationTime;
    float _frameDuration;
    int _frameCount;
    int _frameWidth;
};

#endif // TRAP_GRAPHIC_HPP_
