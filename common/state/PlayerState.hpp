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
#include <chrono>

    #define P_GRAVITY 2000
    #define P_JUMPFORCE 4000
    #define P_MAXSPEED 1000
    #define P_WIDTH 135
    #define P_HEIGHT 135
    #define P_SCALE 0.5f


class PlayerState {
    public:
        PlayerState(int id, int x, int y);
        ~PlayerState();
        void update(float deltaTime);
        int getId() const;
        void setId(int id);
        void setPosition(int x, int y);
        void setMap(const std::vector<Tile> &map);
        enum State {
            RUN,
            JETPACK,
            STUNED,
            DEAD,
        };
        void setState(State state);
        void setJetpacking(bool jetpacking);
        void setReady(bool ready);
        void setSpeed(float speed);
        void addSpeed(float speed, float deltaTime);
        int getPositionX() const;
        int getPositionY() const;
        int getWidth() const;
        int getHeight() const;
        int getSpeed() const;
        int getCoins() const;
        bool isReady() const;
        State getState() const;
        void move(int dx, int dy);
        void addCoin();
        const std::vector<Tile> &getMap() const;
        void removeTile(int x, int y);
        void refreshDeathTime();
        struct CollisionInfo {
            int x;
            int y;
            char type;
        };
        CollisionInfo getCollision(int xOffset) const;
    private:
        int _id;
        float _x;
        float _y;
        int _width;
        int _height;
        float _speed;
        bool _ready;
        int _nbCoins;
        State _state;
        std::vector<Tile> _map;
        std::chrono::time_point<std::chrono::high_resolution_clock> _deathTime;
};


#endif /* !PLAYER_HPP_ */
