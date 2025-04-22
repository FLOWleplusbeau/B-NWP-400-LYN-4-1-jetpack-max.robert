/*
** EPITECH PROJECT, 2025
** bs
** File description:
** SFML.hpp
*/

#ifndef BS_SFML_HPP
#define BS_SFML_HPP

#include "../../common/state/GameState.hpp"
#include "../../common/state/PlayerState.hpp"
#include "PlayerGraphic.hpp"
#include <SFML/Graphics.hpp>
#include "CoinGraphic.hpp"
#include "TrapGraphic.hpp"
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Window/Event.hpp>
#include <memory>
#include <unordered_map>

class SFML {
    public:
        SFML();
        ~SFML();
        void run(GameState &state);
        void processEvents(GameState &state);
        void update(GameState &state);
        void render(GameState::State condition);
    private:
        void renderGame();
        void renderLobby();
        void renderGameOver();
        void processEventsLobby(GameState &state, sf::Event &event);
        void processEventsGame(GameState &state, sf::Event &event);
        void processEventsGameOver(GameState &state, sf::Event &event);
        void createPlayer(std::shared_ptr<PlayerState> playerState);
        void updatePlayers(GameState &state);
        void updateMap(GameState &state);
        void updateBackground(GameState &state);
        sf::RenderWindow                _window;
        sf::Font                        _font;
        std::unordered_map<int, std::unique_ptr<PlayerGraphic>> _players;
        sf::Texture                     _backgroundTexture;
        sf::Sprite                      _background1;
        sf::Sprite                      _background2;
        std::vector<sf::RectangleShape> _mapSprites;
        CoinGraphic                     _coinGraphic;
        TrapGraphic                     _trapGraphic;
        struct TrapInfo {
            float x;
            float y;
            int length;
            TrapOrientation orientation;
        };
        std::vector<TrapInfo> _trapInfos;
        int _winnerId;
};

#endif //BS_SFML_HPP
