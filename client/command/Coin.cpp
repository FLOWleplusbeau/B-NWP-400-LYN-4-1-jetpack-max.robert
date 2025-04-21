/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** coin
*/


#include "Coin.hpp"
#include <memory>

void ClientCommandCoin::apply(GameState &g)
{
    std::weak_ptr<PlayerState> p = g.getPlayer(_id);
    if (p.expired())
        return;

    p.lock()->addCoin();
    p.lock()->removeTile(_x, _y);
}