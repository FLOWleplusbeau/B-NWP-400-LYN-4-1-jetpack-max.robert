/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** ClientCommandMap
*/

#include "Map.hpp"
#include <memory>
#include <iostream>
#include <vector>

void ClientCommandMap::apply(GameState &g) {
    std::weak_ptr<PlayerState> player = g.getPlayer(g.getCurrentPlayerId());
    if (player.expired()) {
        std::cerr << "Player not found." << std::endl;
        return;
    }

    int width = getWidth();
    int height = getHeight();
    std::string mapContent = getMapContent();
    std::vector<Tile> map;
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            int index = y * width + x;
            char type = mapContent[index];
            if (type == COIN || type == ELECTRIC_TRAP) {
                map.emplace_back(type, y, x);
            }
        }
    }
    player.lock()->setMap(map);
}