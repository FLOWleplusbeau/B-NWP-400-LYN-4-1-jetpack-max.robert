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
#include <iostream>

SFML::SFML() {
    _window.create(sf::VideoMode(800, 600), "Jetpack");
    _window.setFramerateLimit(60);
    if (!_backgroundTexture.loadFromFile("client/assets/background.png")) {
        std::cerr << "Failed to load background texture!" << std::endl;
    } else {
        _backgroundSprite.setTexture(_backgroundTexture);
        _backgroundTexture.setRepeated(true);
        sf::Vector2u textureSize = _backgroundTexture.getSize();
        sf::IntRect textureRect(0, 0, 800, textureSize.y);
        if (textureSize.y != 600) {
            textureRect.height = textureSize.y;
            float scaleFactor = 600.0f / textureSize.y;
            _backgroundSprite.setScale(1.0f, scaleFactor);
        }
        _backgroundSprite.setTextureRect(textureRect);
    }
    _backgroundOffset = 0;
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
        _backgroundOffset += 2;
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
    sf::IntRect backgroundRect = _backgroundSprite.getTextureRect();
    backgroundRect.left = _backgroundOffset % backgroundRect.width;
    _backgroundSprite.setTextureRect(backgroundRect);
    for (auto &playerPair : state.getPlayerList()) {
        int id = playerPair.first;
        std::shared_ptr<PlayerState> playerState = playerPair.second;
        if (_players.find(id) == _players.end()) {
            createPlayer(playerState);
        }
        Player &player = _players[id];
        player.setVelocity(0.0f, playerState->getSpeed());
        player.setPosition(200, static_cast<float>(playerState->getPositionY()));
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
    sf::IntRect rect = _backgroundSprite.getTextureRect();
    _window.draw(_backgroundSprite);
    sf::Sprite secondBackground(_backgroundTexture);
    secondBackground.setTextureRect(sf::IntRect(0, 0, rect.width, rect.height));
    secondBackground.setPosition(rect.width - rect.left, 0);
    secondBackground.setScale(_backgroundSprite.getScale());
    _window.draw(secondBackground);
    for (auto &playerPair : _players) {
        playerPair.second.draw(_window);
    }
    _window.display();
}