/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** ClientCommand
*/

#ifndef CLIENTCOMMAND_HPP_
    #define CLIENTCOMMAND_HPP_

#include "../state/GameState.hpp"
#include "../../common/Packet.hpp"


class ClientCommand {
    public:
        virtual ~ClientCommand() = default;
        virtual void apply(GameState &g) = 0;
        virtual Packet getPacket() const = 0;
};

    


#endif /* !CLIENTCOMMAND_HPP_ */
