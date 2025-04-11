/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** MoveCommand
*/

#ifndef MOVECOMMAND_HPP_
    #define MOVECOMMAND_HPP_

#include "ICommand.hpp"
#include "../../common/Packet.hpp"

class MoveCommand : public ICommand {
    public:
        MoveCommand(Packet &packet);
    
        void applyClient(SFML &ca) override;
    private:
        int _x;
        int _y;
};


#endif /* !MOVECOMMAND_HPP_ */
