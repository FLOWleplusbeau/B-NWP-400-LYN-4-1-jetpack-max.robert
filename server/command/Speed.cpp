/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** Speed
*/

#include "Speed.hpp"

void ServerCommandSpeed::apply(Server &s) {
    std::weak_ptr<PlayerState> player = s.getGameState().getPlayer(_id);
    if (player.expired()) {
        return;
    }

    player.lock()->setSpeed(_speed);
    player.lock()->setJetpacking(_jumpacking);
}