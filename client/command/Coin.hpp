/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** Coin
*/

#ifndef COIN_HPP_
    #define COIN_HPP_

    #include "ClientCommand.hpp"
    #include "../../common/command/Coin.hpp"
    
    class ClientCommandCoin : public ClientCommand, public CommandCoin {
        public:
            ClientCommandCoin(Packet &packet) : CommandCoin(packet) {};
            ClientCommandCoin(int id, float x, float y) : CommandCoin(id, x, y) {};
            void print(bool isSend) const override {CommandCoin::print(isSend);};
            void apply(GameState &g) override;
    };
    

#endif /* !COIN_HPP_ */

