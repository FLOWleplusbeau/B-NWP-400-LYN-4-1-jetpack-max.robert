/*
** EPITECH PROJECT, 2025
** Jetpack
** File description:
** Player
*/

#ifndef GRAPHICS_PLAYER_HPP_
    #define GRAPHICS_PLAYER_HPP_

    #include <SFML/Graphics.hpp>
    #include <SFML/Graphics/RectangleShape.hpp>
    #include <SFML/Graphics/Sprite.hpp>
    #include <SFML/Graphics/Texture.hpp>
    #include <memory>
    #include "../../common/state/PlayerState.hpp"
    #define SPSHEET_PATH "client/assets/player_sprite_sheet.png"

class PlayerGraphic {
    public:
        PlayerGraphic();
        ~PlayerGraphic();
        void update(std::shared_ptr<PlayerState>, float deltaTime);
        void draw(sf::RenderWindow &window, bool debug = false);
        bool isReady() const;
        int getCoins() const;
    private:
        sf::Texture _texture;
        sf::Sprite _sprite;
        bool _ready;
        int _nbCoins;
};

#endif /* !GRAPHICS_PLAYER_HPP_ */
