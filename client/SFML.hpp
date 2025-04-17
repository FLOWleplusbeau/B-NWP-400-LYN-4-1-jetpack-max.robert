/*
** EPITECH PROJECT, 2025
** bs
** File description:
** SFML.hpp
*/

#ifndef BS_SFML_HPP
#define BS_SFML_HPP

#include "../common/state/GameState.hpp"
#include "../common/state/PlayerState.hpp"
#include <SFML/Graphics.hpp>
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
        void createCube(std::shared_ptr<PlayerState> player);
        void drawCube(std::shared_ptr<PlayerState> player);

        sf::RenderWindow _window;
        std::unordered_map<int, sf::RectangleShape> _cubes;
};

#endif //BS_SFML_HPP