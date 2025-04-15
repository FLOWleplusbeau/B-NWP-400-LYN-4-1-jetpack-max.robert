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
#include <iostream>

SFML::SFML() {
    // Create the main window
    _window.create(sf::VideoMode(800, 600), "Jetpack");
    _window.setFramerateLimit(60);
}

SFML::~SFML() {
    if (_window.isOpen())
        _window.close();
}

void SFML::run(GameState &state) {
    sf::Clock clock;
    while (_window.isOpen()) {

        // sf::Time elapsed = clock.restart();
        // float deltaTime = elapsed.asSeconds();
        std::cout << "DeltaTime: " << state.getDeltaTime() << std::endl;
        processEvents(state, state.getDeltaTime());
        state.update();
        update(state);
        render();
    }
}

void SFML::processEvents(GameState &state, float deltaTime) {
    sf::Event event;
    std::shared_ptr<PlayerState> player = state.getPlayer(state.getCurrentPlayerId());

    while (_window.pollEvent(event)) {
        if (event.type == sf::Event::Closed)
            _window.close();
        if (!player)
            continue;
        if (event.type == sf::Event::KeyPressed) {
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up) ||
                sf::Keyboard::isKeyPressed(sf::Keyboard::Z) ||
                sf::Keyboard::isKeyPressed(sf::Keyboard::W))
                {
                    player->addSpeed(JUMPFORCE, deltaTime);
                }
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down) ||
                sf::Keyboard::isKeyPressed(sf::Keyboard::S))
                player->move(0, 10);
    
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left) ||
                sf::Keyboard::isKeyPressed(sf::Keyboard::Q) ||
                sf::Keyboard::isKeyPressed(sf::Keyboard::A))
                player->move(-10, 0);
    
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right) ||
                sf::Keyboard::isKeyPressed(sf::Keyboard::D))
                player->move(10, 0);
        }
    }

}

void SFML::update(GameState &state) {
    for (auto &player : state.getPlayerList()) {
        if (_cubes.find(player.first) == _cubes.end()) {
            createCube(player.second);

        }
        _cubes[player.first].setPosition(player.second->getPositionX(), player.second->getPositionY());
    }
    for (auto it = _cubes.begin(); it != _cubes.end();) {
        if (state.getPlayer(it->first) == nullptr) {
            it = _cubes.erase(it);
        } else {
            ++it;
        }
    }
}

void SFML::createCube(std::shared_ptr<PlayerState> player) {
    sf::RectangleShape cube(sf::Vector2f(player->getWidth(), player->getHeight()));
    cube.setFillColor(sf::Color::Green);
    cube.setPosition(player->getPositionX(), player->getPositionY());
    _cubes[player->getId()] = cube;
}

void SFML::render() {
    _window.clear(sf::Color::Black);
    for (auto &pair : _cubes) {
        _window.draw(pair.second);
    }
    _window.display();
}