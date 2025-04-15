/*
** EPITECH PROJECT, 2025
** bs
** File description:
** SFML.cpp
*/

#include "SFML.hpp"
#include "../state/GameState.hpp"
#include "../state/PlayerState.hpp"
#include <memory>

SFML::SFML() {
    _window.create(sf::VideoMode(800, 600), "Jetpack");
    _window.setFramerateLimit(60);
    // Chargement du fond
    // if (!_backgroundTexture.loadFromFile("client/assets/background.png")) {
    //     std::cerr << "Failed to load background texture!" << std::endl;
    // } else {
    //     _backgroundSprite.setTexture(_backgroundTexture);
    // }
}

SFML::~SFML() {
    if (_window.isOpen())
        _window.close();
}

void SFML::run(GameState &state) {
    sf::Clock clock;
    while (_window.isOpen()) {
        sf::Time elapsed = clock.restart();
        float deltaTime = elapsed.asSeconds();
        processEvents(state, deltaTime);
        state.update(deltaTime);
        update(state);
        render();
    }
}

void SFML::processEvents(GameState &state, float deltaTime) {
    sf::Event event;
    std::shared_ptr<PlayerState> playerState = state.getPlayer(state.getCurrentPlayerId());

    while (_window.pollEvent(event)) {
        if (event.type == sf::Event::Closed)
            _window.close();
        if (!playerState)
            continue;
    }
    if (playerState) {
        playerState->move(5, 0);
        if (_players.find(playerState->getId()) != _players.end()) {
            Player &player = _players[playerState->getId()];
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space) ||
                sf::Mouse::isButtonPressed(sf::Mouse::Left)) {
                player.activateJetpack(true);
                playerState->addSpeed(JUMPFORCE, deltaTime);
            } else {
                player.activateJetpack(false);
            }
        }
    }
}

void SFML::update(GameState &state) {
    for (auto &playerPair : state.getPlayerList()) {
        int id = playerPair.first;
        std::shared_ptr<PlayerState> playerState = playerPair.second;
        if (_players.find(id) == _players.end()) {
            createPlayer(playerState);
        }
        Player &player = _players[id];
        player.setVelocity(5.0f, playerState->getSpeed());
        player.setPosition(static_cast<float>(playerState->getPositionX()),
                           static_cast<float>(playerState->getPositionY()));
        player.update(1.0f/60.0f);
    }
    for (auto it = _players.begin(); it != _players.end();) {
        if (state.getPlayer(it->first) == nullptr) {
            it = _players.erase(it);
        } else {
            ++it;
        }
    }
}

void SFML::createPlayer(std::shared_ptr<PlayerState> playerState) {
    Player player(playerState->getId());
    player.init();
    player.setPosition(static_cast<float>(playerState->getPositionX()),
                       static_cast<float>(playerState->getPositionY()));
    _players[playerState->getId()] = player;
}

void SFML::render() {
    _window.clear(sf::Color::Black);
    // _window.draw(_backgroundSprite);
    for (auto &playerPair : _players) {
        playerPair.second.draw(_window);
    }
    _window.display();
}
