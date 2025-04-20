/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** Ready
*/

#include "Ready.hpp"
#include "../Server.hpp"

void ServerCommandReady::apply(Server &s)
{
    std::shared_ptr<PlayerState> p = s.getGameState().getPlayer(_id);
    if (p == nullptr) {
        return;
    }
    p->setReady(_ready);
}