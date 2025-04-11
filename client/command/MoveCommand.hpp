/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** MoveCommand
*/

#ifndef MOVECOMMAND_HPP_
    #define MOVECOMMAND_HPP_

#include "ClientCommand.hpp"
#include "../../common/Packet.hpp"

class MoveCommand : public ClientCommand {
    public:
        MoveCommand(Packet &packet);
    
        void apply(GameState &g) override;
    private:
        int _x;
        int _y;
};


#endif /* !MOVECOMMAND_HPP_ */
