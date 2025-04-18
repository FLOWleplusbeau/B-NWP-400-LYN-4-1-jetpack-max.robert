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
#include <SFML/Graphics/RectangleShape.hpp>
#include <memory>
#include <unordered_map>

class SFML {
    public:
        SFML();
        ~SFML();
        void run(GameState &state);
    private:
        void processEvents(GameState &state, float deltaTime);
        void update(GameState &state);
        void render();
        void createPlayer(std::shared_ptr<PlayerState> playerState);
    private:
        sf::RenderWindow                _window;
        std::unordered_map<int, std::unique_ptr<PlayerGraphic>> _players;
        sf::Texture                     _backgroundTexture;
        sf::Sprite                      _backgroundSprite;
        int                             _backgroundOffset;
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
};

#endif //BS_SFML_HPP
