/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** Client
*/

#ifndef CLIENT_HPP_
    #define CLIENT_HPP_

#include "../common/Socket.hpp"
#include "SFML.hpp"
#include "../common/CommandFactory.hpp"
#include "command/ICommand.hpp"

class Client {
    public:
        Client(const std::string &address, int port);
        ~Client();
        int run();
        int runConnection();
        int connectServer(const std::string &address, int port);
        void disconnect();
    private:
        Socket _socket;
        SFML _app;
        CommandFactory<ICommand> _commandFactory;
        int _id;
};


#endif /* !CLIENT_HPP_ */
