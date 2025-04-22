/*
** EPITECH PROJECT, 2025
** bs
** File description:
** SFML.cpp
*/

#include "SFML.hpp"
#include "../../common/state/GameState.hpp"
#include "../../common/state/PlayerState.hpp"
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/Text.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <memory>
#include <iostream>
#include <vector>

SFML::SFML() {
    _window.create(sf::VideoMode(800, 600), "Jetpack");
    if (!_backgroundTexture.loadFromFile("client/assets/background.png")) {
       throw std::runtime_error("Failed to load background texture");
    }
    if (!_font.loadFromFile("client/assets/jetpack_font.ttf")) {
        std::cerr << "Failed to load font" << std::endl;
        return;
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
}

SFML::~SFML() {
    if (_window.isOpen())
        _window.close();
}

void SFML::run(GameState &state) {
    while (_window.isOpen()) {
        processEvents(state);
        state.update();
        update(state);
        render(state.getState());
    }
}

void SFML::processEvents(GameState &state) {
    sf::Event event;

    while (_window.pollEvent(event)) {
        if (event.type == sf::Event::Closed)
            _window.close();
        switch (state.getState()) {
            case GameState::LOBBY:
                processEventsLobby(state, event);
                break;
            case GameState::GAME:
                processEventsGame(state, event);
                break;
            case GameState::GAMEOVER:
                processEventsGameOver(state, event);
                break;
        }
    }
}

void SFML::processEventsLobby(GameState &state, sf::Event &event) {
    std::weak_ptr<PlayerState> playerState = state.getPlayer(state.getCurrentPlayerId());

    if (playerState.lock() == nullptr) {
        return;
    }
    if (_players.find(playerState.lock()->getId()) == _players.end()) {
        return;
    }

    bool isReady = playerState.lock()->isReady();

    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Space) {
            playerState.lock()->setReady(!isReady);
        }
    }
}

void SFML::processEventsGame(GameState &state, sf::Event &event) {
    std::weak_ptr<PlayerState> playerState = state.getPlayer(state.getCurrentPlayerId());

    if (playerState.lock() == nullptr) {
        return;
    }
    if (_players.find(playerState.lock()->getId()) == _players.end()) {
        return;
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space) ||
        sf::Mouse::isButtonPressed(sf::Mouse::Left)) {
        playerState.lock()->setJetpacking(true);
    } else {
        playerState.lock()->setJetpacking(false);
    }
}

void SFML::processEventsGameOver(GameState &state, sf::Event &event) {
    // Implement game over event processing logic here
}

void SFML::update(GameState &state) {
    updatePlayers(state);
    updateMap(state);
    updateBackground(state);
    _coinGraphic.update(state.getDeltaTime());
    _trapGraphic.update(state.getDeltaTime());
    _winnerId = state.getWinnerId();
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
            trap.x = map[i].getX() * TILE_SIZE - state.getOffset() + (trap.length * TILE_SIZE) / 2.0f;
            trap.y = map[i].getY() * TILE_SIZE + TILE_SIZE / 2.0f;
        } else {
            trap.orientation = VERTICAL;
            trap.length = verticalLength;
            trap.x = map[i].getX() * TILE_SIZE - state.getOffset() + TILE_SIZE / 2.0f;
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
        float posX = tile.getX() * TILE_SIZE - state.getOffset();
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
    int offsetX = static_cast<int>(state.getOffset()) % _backgroundTexture.getSize().x;
    _background1.setPosition(-offsetX, 0);
    _background2.setPosition(_backgroundTexture.getSize().x - offsetX, 0);
}

void SFML::render(GameState::State condition) {
    _window.clear(sf::Color::Black);
    switch (condition) {
        case GameState::LOBBY:
            renderLobby();
            break;
        case GameState::GAME:
            renderGame();
            break;
        case GameState::GAMEOVER:
            renderGameOver();
            break;
    }
    _window.display();
}

void SFML::renderGame() {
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
    int offsetY = 0;
    for (auto &playerPair : _players) {
        sf::Text coins;
        std::string str = "Player " + std::to_string(playerPair.first) +
            " Coins: " + std::to_string(playerPair.second->getCoins());
        coins.setString(str);
        coins.setFont(_font);
        coins.setCharacterSize(30);
        coins.setFillColor(sf::Color::White);
        coins.setPosition(0, offsetY);
        _window.draw(coins);
        offsetY += 40;
    }
}

void SFML::renderLobby() {
    sf::Text text;
    text.setFont(_font);
    text.setString("Lobby");
    text.setCharacterSize(50);
    text.setFillColor(sf::Color::White);
    text.setPosition(350, 200);
    int offsetX = 100;
    for (auto &playerPair : _players) {
        sf::Text id;
        sf::Text r_state;
        id.setFont(_font);
        r_state.setFont(_font);
        id.setString(std::to_string(playerPair.first));
        id.setCharacterSize(30);
        id.setFillColor(sf::Color::White);
        id.setPosition(offsetX, 300);
        bool isReady = playerPair.second.get()->isReady();
        r_state.setCharacterSize(30);
        r_state.setFillColor(isReady ? sf::Color::Green : sf::Color::Red);
        r_state.setString(isReady ? "READY" : "NOT READY");
        r_state.setPosition(offsetX, 350);
        _window.draw(id);
        _window.draw(r_state);
        offsetX += 200;
    }
    _window.draw(text);
}

void SFML::renderGameOver() {
    sf::Text text;
    text.setFont(_font);
    text.setString("Game Over");
    text.setCharacterSize(50);
    text.setFillColor(sf::Color::White);
    text.setPosition(350, 200);
    sf::Text winner;
    std::string str = "Winner: Player " + std::to_string(_winnerId);
    winner.setFont(_font);
    winner.setString(str);
    winner.setCharacterSize(30);
    winner.setFillColor(sf::Color::White);
    winner.setPosition(350, 300);
    _window.draw(text);
    _window.draw(winner);
}