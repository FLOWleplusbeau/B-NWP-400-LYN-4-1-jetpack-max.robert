/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** Player
*/

#ifndef PLAYER_HPP_
    #define PLAYER_HPP_

#include <vector>
#include "../Tile.hpp"

    #define GRAVITY 20
    #define JUMPFORCE 100
    #define P_WIDTH 134
    #define P_HEIGHT 133
    #define P_SCALE 0.5f

enum Effect {
    IDLE,
    RUN,
    FALL,
    BLOCKED,
    STUNED,
    ON_FIRE
};

class PlayerState {
    public:
        PlayerState(int id, int x, int y);
        ~PlayerState();
        void update(float deltaTime);
        int getId() const;
        void setId(int id);
        void setPosition(int x, int y);
        void addSpeed(float speed, float deltaTime);
        int getPositionX() const;
        int getPositionY() const;
        int getWidth() const;
        int getHeight() const;
        int getSpeed() const;
        void move(int dx, int dy);
        void setMap(const std::vector<Tile> &map);
        const std::vector<Tile> &getMap() const;
    private:
        int _id;
        int _x;
        int _y;
        int _width;
        int _height;
        float _speed;
        std::vector<Tile> _map;
};


#endif /* !PLAYER_HPP_ */
