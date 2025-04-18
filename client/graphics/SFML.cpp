/*
** EPITECH PROJECT, 2025
** bs
** File description:
** SFML.cpp
*/

#include "SFML.hpp"
#include "../../common/state/GameState.hpp"
#include "../../common/state/PlayerState.hpp"
#include <SFML/Graphics/RectangleShape.hpp>
#include <memory>
#include <iostream>
#include <vector>

SFML::SFML() {
    _window.create(sf::VideoMode(800, 600), "Jetpack");
    _window.setFramerateLimit(60);
    if (!_backgroundTexture.loadFromFile("client/assets/background.png")) {
        std::cerr << "Failed to load background texture!" << std::endl;
    } else {
        _backgroundSprite.setTexture(_backgroundTexture);
        sf::Vector2u textureSize = _backgroundTexture.getSize();
        sf::IntRect textureRect(0, 0, textureSize.x, textureSize.y);
        _backgroundSprite.setTextureRect(textureRect);
        if (textureSize.y != 600) {
            float scaleFactor = 600.0f / textureSize.y;
            _backgroundSprite.setScale(1.0f, scaleFactor);
        }
    }
    _backgroundOffset = 0;
}

SFML::~SFML() {
    if (_window.isOpen())
        _window.close();
}

void SFML::run(GameState &state) {
    while (_window.isOpen()) {
        processEvents(state, state.getDeltaTime());
        state.update();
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
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space) ||
                sf::Mouse::isButtonPressed(sf::Mouse::Left)) {
                playerState->addSpeed(JUMPFORCE, deltaTime);
            }
        }
    }
}

void SFML::update(GameState &state) {
    sf::Vector2u textureSize = _backgroundTexture.getSize();
    _backgroundOffset = _backgroundOffset % textureSize.x;
    for (auto &playerPair : state.getPlayerList()) {
        int id = playerPair.first;
        std::shared_ptr<PlayerState> playerState = playerPair.second;
        if (_players.find(id) == _players.end()) {
            createPlayer(playerState);
        }
        _players[id]->update(playerState);
    }
    for (auto it = _players.begin(); it != _players.end();) {
        if (state.getPlayer(it->first) == nullptr) {
            it = _players.erase(it);
        } else {
            ++it;
        }
    }
    std::weak_ptr<PlayerState> currentPlayer = state.getPlayer(state.getCurrentPlayerId());
    if (currentPlayer.expired()) {
        std::cerr << "Current player not found." << std::endl;
        return;
    }
    std::vector<Tile> map = currentPlayer.lock()->getMap();
    _mapSprites.clear();
    for (const auto &tile : map) {
        if (tile.getType() == COIN) {
            sf::RectangleShape sprite;
            sprite.setPosition(tile.getX() * 32, tile.getY() * 32);
            sprite.setSize(sf::Vector2f(32, 32));
            sprite.setFillColor(sf::Color::Yellow);
            _mapSprites.push_back(sprite);
        } else if (tile.getType() == ELECTRIC_TRAP) {
            sf::RectangleShape sprite;
            sprite.setPosition(tile.getX() * 32, tile.getY() * 32);
            sprite.setSize(sf::Vector2f(32, 32));
            sprite.setFillColor(sf::Color::Red);
            _mapSprites.push_back(sprite);
        }
    }
}

void SFML::createPlayer(std::shared_ptr<PlayerState> playerState) {
    _players[playerState->getId()] = std::make_unique<PlayerGraphic>();
}

void SFML::render() {
    _window.clear(sf::Color::Black);
    sf::Vector2u textureSize = _backgroundTexture.getSize();
    _backgroundSprite.setPosition(-_backgroundOffset, 0);
    _window.draw(_backgroundSprite);
    sf::Sprite secondBackground(_backgroundTexture);
    secondBackground.setTextureRect(_backgroundSprite.getTextureRect());
    secondBackground.setPosition(textureSize.x - _backgroundOffset, 0);
    secondBackground.setScale(_backgroundSprite.getScale());
    _window.draw(secondBackground);
    for (auto &playerPair : _players) {
        playerPair.second->draw(_window);
    }
    for (const auto &sprite : _mapSprites) {
        _window.draw(sprite);
    }
    _window.display();
}
