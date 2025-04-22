/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** Dead
*/

#include "Dead.hpp"
#include <memory>

void ClientCommandDead::apply(GameState &g)
{
    std::weak_ptr<PlayerState> player = g.getPlayer(this->_id);
    if (player.expired())
        return;
    player.lock()->setState(PlayerState::STUNED);
    player.lock()->refreshDeathTime();
}