/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** Coin
*/

#ifndef COMMAND_COIN_HPP_
    #define  COMMAND_COIN_HPP_

    #include "Command.hpp"

class CommandCoin : public Command {
    public:
        CommandCoin(Packet &packet);
        CommandCoin(int id, int x, int y);
    
        Packet getPacket() const override;
        void print(bool isSend) const override;
    protected:
        int _id;
        int _x;
        int _y;
};
    


#endif /* !COMMAND_COIN_HPP_ */
