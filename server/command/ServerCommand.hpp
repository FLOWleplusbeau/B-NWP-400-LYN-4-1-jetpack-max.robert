/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** ServerCommand
*/

#ifndef SERVERCOMMAND_HPP_
    #define SERVERCOMMAND_HPP_

    #include "../Server.hpp"

class ServerCommand {
    public:
        virtual ~ServerCommand() = default;
        virtual void apply(Server &s) = 0;
        virtual void print(bool isSend) const = 0;
};

#endif /* !SERVERCOMMAND_HPP_ */
