/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** ClientCommandMap
*/

#include "Map.hpp"
#include <memory>
#include <iostream>

void ClientCommandMap::apply(GameState &g) {
    std::weak_ptr<PlayerState> player = g.getPlayer(g.getCurrentPlayerId());
    int width = getWidth();
    int height = getHeight();
    std::string mapContent = getMapContent();
    std::cout << "Map content: " << mapContent << std::endl;
}