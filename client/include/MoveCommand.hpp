/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** MoveCommand
*/

#ifndef MOVECOMMAND_HPP_
    #define MOVECOMMAND_HPP_

#include "../../shared/include/ICommand.hpp"
#include "../../shared/include/Packet.hpp"

class MoveCommand : public ICommand {
    public:
        MoveCommand(Packet &packet);
    
        void applyClient(SFML &ca) override;
        void applyServer(Server &s) override;
    private:
        int _x;
        int _y;
};


#endif /* !MOVECOMMAND_HPP_ */
