/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** SetIdCommand
*/

#ifndef SETIDCOMMAND_HPP_
    #define SETIDCOMMAND_HPP_

#include "ClientCommand.hpp"

class SetIdCommand : public ClientCommand {
    public:
        SetIdCommand(Packet &packet);
    
        void apply(GameState &g) override;
    private:
        int _id;
};

#endif /* !SETIDCOMMAND_HPP_ */
