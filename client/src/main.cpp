/*
** EPITECH PROJECT, 2025
** bs
** File description:
** main.cpp
*/

#include "../include/SFML.hpp"
#include <sys/socket.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

#include <iostream>
#include <string>
#include <cstring>
#include <arpa/inet.h>
#include "../../shared/include/Socket.hpp"

int main(int ac, char **av) {
    try {
        int port = (ac > 1) ? std::stoi(av[1]) : 0;

        Socket clientSocket;
        clientSocket.connectAddress("127.0.0.1", port);

        std::string message = clientSocket.receive();
        std::cout << "Message from server: " << message << std::endl;
    } catch (const std::exception &e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return -1;
    }

    SFML app;
    app.run();

    return 0;
}