/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** ClientCommand
*/

#ifndef CLIENTCOMMAND_HPP_
    #define CLIENTCOMMAND_HPP_

#include "../../common/state/GameState.hpp"


class ClientCommand {
    public:
        virtual ~ClientCommand() = default;
        virtual void apply(GameState &g) = 0;
        virtual void print(bool isSend) const = 0 ;
};

    


#endif /* !CLIENTCOMMAND_HPP_ */
