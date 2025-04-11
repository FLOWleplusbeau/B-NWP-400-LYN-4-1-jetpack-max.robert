/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** ConnectPlayerCommand
*/

#include "ConnectPlayerCommand.hpp"

ConnectPlayerCommand::ConnectPlayerCommand(Packet &packet)
{
    _id = packet.readInt();
}

void ConnectPlayerCommand::apply(GameState &g)
{
    g.addPlayer(_id);
}