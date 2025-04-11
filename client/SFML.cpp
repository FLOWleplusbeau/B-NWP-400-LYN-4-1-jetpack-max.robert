/*
** EPITECH PROJECT, 2025
** bs
** File description:
** SFML.cpp
*/

#include "SFML.hpp"
#include "state/GameState.hpp"
#include "state/PlayerState.hpp"
#include <memory>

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

void SFML::run(GameState &state) {
    while (_window.isOpen()) {
        processEvents(state);
        update(state);
        render();
    }
}

void SFML::processEvents(GameState &state) {
    sf::Event event;
    while (_window.pollEvent(event)) {
        if (event.type == sf::Event::Closed)
            _window.close();
    }

    std::shared_ptr<PlayerState> player = state.getPlayer(0);
    if (!player)
        return;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Z) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::W))
        player->move(0, -player->getSpeed());

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::S))
        player->move(0, player->getSpeed());

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Q) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::A))
        player->move(-player->getSpeed(), 0);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::D))
        player->move(player->getSpeed(), 0);
}

void SFML::update(GameState &state) {
    sf::Vector2f position = _cube.getPosition();
    sf::Vector2f size = _cube.getSize();

    std::shared_ptr<PlayerState> player = state.getPlayer(0);
    if (player) {
        position.x = player->getPositionX();
        position.y = player->getPositionY();
        _cube.setPosition(position);
    }
}

void SFML::render() {
    _window.clear(sf::Color::Black);
    _window.draw(_cube);
    _window.display();
}