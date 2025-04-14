/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** ClientCommandConnectPlayer
*/


#include "ConnectPlayer.hpp"

void ClientCommandConnectPlayer::apply(GameState &g) {
    g.addPlayer(_id);
}

