/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** Tile
*/

#ifndef TILE_HPP_
    #define TILE_HPP_

    #define COIN 'c'
    #define ELECTRIC_TRAP 'e'
    #define TILE_SIZE 64


class Tile {
    public:
        Tile(char type, int x, int y);
        ~Tile();
        char getType() const;
        int getX() const;
        int getY() const;
    private:
        char _type;
        int _x;
        int _y;
};

#endif /* !TILE_HPP_ */
