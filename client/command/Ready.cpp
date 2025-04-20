/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** Ready
*/

#include "Ready.hpp"

void ClientCommandReady::apply(GameState &g) {
    std::shared_ptr<PlayerState> player = g.getPlayer(_id);

    if (!player)
        return;
    player->setReady(_ready);
}