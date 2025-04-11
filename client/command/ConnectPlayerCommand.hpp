/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** ConnectPlayerCommand
*/

#ifndef CONNECTPLAYERCOMMAND_HPP_
    #define CONNECTPLAYERCOMMAND_HPP_

 #include "ClientCommand.hpp"

class ConnectPlayerCommand : public ClientCommand {
    public:
        ConnectPlayerCommand(Packet &packet);
    
        void apply(GameState &g) override;
    private:
        int _id;
};

#endif /* !CONNECTPLAYERCOMMAND_HPP_ */
