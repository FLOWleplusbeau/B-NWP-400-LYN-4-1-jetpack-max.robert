/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** Player
*/

#ifndef PLAYER_HPP_
    #define PLAYER_HPP_

class PlayerState {
    public:
        PlayerState(int id, int x, int y);
        ~PlayerState();
        void update();
        int getId() const;
        void setId(int id);
        void setPosition(int x, int y);
        int getPositionX() const;
        int getPositionY() const;
        int getWidth() const;
        int getHeight() const;
        int getSpeed() const;
        void move(int dx, int dy);
    private:
        int _id;
        int _x;
        int _y;
        int _width;
        int _height;
        int _speed;
};


#endif /* !PLAYER_HPP_ */
