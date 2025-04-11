/*
** EPITECH PROJECT, 2025
** bs
** File description:
** SFML.hpp
*/

#ifndef BS_SFML_HPP
#define BS_SFML_HPP

#include "state/GameState.hpp"
#include <SFML/Graphics.hpp>

class SFML {
    public:
        SFML();
        ~SFML();

        void run(GameState &state);
    private:
        sf::RenderWindow _window;
        sf::RectangleShape _cube;
        float _cubeSpeed;

        void processEvents(GameState &state);
        void update(GameState &state);
        void render();
};

#endif //BS_SFML_HPP