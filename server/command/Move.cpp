/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** Move
*/

#include "Move.hpp"
#include "../Server.hpp"
#include <memory>

void ServerCommandMove::apply(Server &s) {
    
    std::shared_ptr<PlayerState> player = s.getGameState().getPlayer(_id);
    if (!player) {
        return;
    }

    player->setPosition(_x, _y);
}