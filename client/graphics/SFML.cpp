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
    // _window.setFramerateLimit(60);
    if (!_backgroundTexture.loadFromFile("client/assets/background.png")) {
       throw std::runtime_error("Failed to load background texture");
    }
    sf::Vector2u textureSize = _backgroundTexture.getSize();
    sf::IntRect textureRect(0, 0, textureSize.x, textureSize.y);
    float scaleFactor = 600.0f / textureSize.y;
    _background1.setTexture(_backgroundTexture);
    _background1.setTextureRect(textureRect);
    _background1.setScale(1.0f, scaleFactor);
    _background2.setTexture(_backgroundTexture);
    _background2.setTextureRect(textureRect);
    _background2.setScale(1.0f, scaleFactor);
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
        if (_players.find(playerState->getId()) != _players.end()) {
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space) ||
                sf::Mouse::isButtonPressed(sf::Mouse::Left)) {
                playerState->addSpeed(JUMPFORCE, deltaTime);
            }
        }
    }
}

void SFML::update(GameState &state) {
    updatePlayers(state);
    updateMap(state);
    updateBackground(state);
    _coinGraphic.update(state.getDeltaTime());
    _trapGraphic.update(state.getDeltaTime());
}

void SFML::updatePlayers(GameState &state) {
    for (auto &playerPair : state.getPlayerList()) {
        int id = playerPair.first;
        std::shared_ptr<PlayerState> playerState = playerPair.second;
        if (_players.find(id) == _players.end()) {
            createPlayer(playerState);
        }
        _players[id]->update(playerState, state.getDeltaTime());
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
    _players[playerState->getId()] = std::make_unique<PlayerGraphic>();
}

void SFML::updateMap(GameState &state) {
    std::weak_ptr<PlayerState> currentPlayer = state.getPlayer(state.getCurrentPlayerId());
    if (currentPlayer.expired()) {
        std::cerr << "Current player not found." << std::endl;
        return;
    }
    const float tilesize = static_cast<float>(TILE_SIZE);
    std::vector<Tile> map = currentPlayer.lock()->getMap();
    _mapSprites.clear();
    _trapInfos.clear();
    std::vector<bool> processed(map.size(), false);
    for (size_t i = 0; i < map.size(); ++i) {
        if (processed[i] || map[i].getType() != ELECTRIC_TRAP)
            continue;
        int horizontalLength = 1;
        for (size_t j = i + 1; j < map.size(); ++j) {
            if (map[j].getType() == ELECTRIC_TRAP && 
                map[j].getY() == map[i].getY() && 
                map[j].getX() == map[i].getX() + horizontalLength) {
                processed[j] = true;
                horizontalLength++;
            } else {
                break;
            }
        }
        int verticalLength = 1;
        for (size_t j = i + 1; j < map.size(); ++j) {
            if (map[j].getType() == ELECTRIC_TRAP && 
                map[j].getX() == map[i].getX() && 
                map[j].getY() == map[i].getY() + verticalLength) {
                processed[j] = true;
                verticalLength++;
            } else {
                break;
            }
        }
        TrapInfo trap;
        if (horizontalLength > verticalLength) {
            trap.orientation = HORIZONTAL;
            trap.length = horizontalLength;
            trap.x = map[i].getX() * TILE_SIZE - _backgroundOffset + (trap.length * TILE_SIZE) / 2.0f;
            trap.y = map[i].getY() * TILE_SIZE + TILE_SIZE / 2.0f;
        } else {
            trap.orientation = VERTICAL;
            trap.length = verticalLength;
            trap.x = map[i].getX() * TILE_SIZE - _backgroundOffset + TILE_SIZE / 2.0f;
            trap.y = map[i].getY() * TILE_SIZE + (trap.length * TILE_SIZE) / 2.0f;
        }
        float posX = trap.x - (trap.length * TILE_SIZE) / 2.0f;
        if (posX + trap.length * TILE_SIZE >= 0 && posX <= 800) {
            _trapInfos.push_back(trap);
        }
        processed[i] = true;
    }
    for (const auto &tile : map) {
        if (tile.getType() != COIN)
            continue;
        float posX = tile.getX() * TILE_SIZE - _backgroundOffset;
        float posY = tile.getY() * TILE_SIZE;
        if (posX + TILE_SIZE < 0 || posX > 800) {
            continue;
        }
        sf::RectangleShape sprite;
        sprite.setPosition(posX + tilesize/2, posY + tilesize/2);
        sprite.setSize(sf::Vector2f(TILE_SIZE, TILE_SIZE));
        sprite.setFillColor(sf::Color::Transparent);
        _mapSprites.push_back(sprite);
    }
}

void SFML::updateBackground(GameState &state) {
    _backgroundOffset = _backgroundOffset + 200 * state.getDeltaTime();
    std::cout << "DeltaTime: " << state.getDeltaTime() << std::endl;
    std::cout << "Background Offset: " << _backgroundOffset << std::endl;
    int offsetX = static_cast<int>(_backgroundOffset) % _backgroundTexture.getSize().x;
    _background1.setPosition(-offsetX, 0);
    _background2.setPosition(_backgroundTexture.getSize().x - offsetX, 0);
}

void SFML::render() {
    _window.clear(sf::Color::Black);
    _window.draw(_background1);
    _window.draw(_background2);
    for (const auto &sprite : _mapSprites) {
        _coinGraphic.draw(_window, sprite.getPosition().x, sprite.getPosition().y);
    }
    for (const auto &trap : _trapInfos) {
        _trapGraphic.draw(_window, trap.x, trap.y, trap.orientation, trap.length);
    }
    for (auto &playerPair : _players) {
        playerPair.second->draw(_window);
    }
    _window.display();
}
