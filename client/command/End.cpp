/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** End
*/

#include "End.hpp"

void ClientCommandEnd::apply(GameState &g) {
    g.setState(GameState::State::GAMEOVER);
    g.setWinnerId(_id);
}
