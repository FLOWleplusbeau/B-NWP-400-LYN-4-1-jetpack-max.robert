/*
** EPITECH PROJECT, 2025
** bs
** File description:
** SFML.hpp
*/

#ifndef BS_SFML_HPP
#define BS_SFML_HPP

#include <SFML/Graphics.hpp>

class SFML {
    public:
        SFML();
        ~SFML();

        void run();
        void setCubePosition(float x, float y);
        int getCubeX() const;
        int getCubeY() const;
    private:
        sf::RenderWindow _window;
        sf::RectangleShape _cube;
        float _cubeSpeed;

        void processEvents();
        void update();
        void render();
};

#endif //BS_SFML_HPP