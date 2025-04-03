/*
** EPITECH PROJECT, 2025
** bs
** File description:
** SFML.cpp
*/

#include "../include/SFML.hpp"

SFML::SFML() : _cubeSpeed(5.0f) {
    // Create the main window
    _window.create(sf::VideoMode(800, 600), "Cube Movement");
    _window.setFramerateLimit(60);

    _cube.setSize(sf::Vector2f(50, 50));
    _cube.setFillColor(sf::Color::Blue);
    _cube.setPosition(375, 275);
}

SFML::~SFML() {
    if (_window.isOpen())
        _window.close();
}

void SFML::run() {
    while (_window.isOpen()) {
        processEvents();
        update();
        render();
    }
}

void SFML::processEvents() {
    sf::Event event;
    while (_window.pollEvent(event)) {
        if (event.type == sf::Event::Closed)
            _window.close();
    }

    // Handle keyboard input for cube movement
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Z) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::W))
        _cube.move(0, -_cubeSpeed);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::S))
        _cube.move(0, _cubeSpeed);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Q) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::A))
        _cube.move(-_cubeSpeed, 0);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::D))
        _cube.move(_cubeSpeed, 0);
}

void SFML::update() {
    // Keep the cube within window bounds
    sf::Vector2f position = _cube.getPosition();
    sf::Vector2f size = _cube.getSize();

    if (position.x < 0)
        _cube.setPosition(0, position.y);
    if (position.x + size.x > _window.getSize().x)
        _cube.setPosition(_window.getSize().x - size.x, position.y);
    if (position.y < 0)
        _cube.setPosition(position.x, 0);
    if (position.y + size.y > _window.getSize().y)
        _cube.setPosition(position.x, _window.getSize().y - size.y);
}

void SFML::render() {
    _window.clear(sf::Color::Black);
    _window.draw(_cube);
    _window.display();
}

void SFML::setCubePosition(float x, float y) {
    _cube.setPosition(x, y);
}