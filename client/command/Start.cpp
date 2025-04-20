/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** Start
*/

#include "Start.hpp"

void ClientCommandStart::apply(GameState &g) {
    g.setState(GameState::GAME);
}