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
#include <thread>
#include <unistd.h>

#include <iostream>
#include <string>
#include <cstring>
#include <arpa/inet.h>
#include "../../shared/include/Socket.hpp"

void receiveMessage(Socket &clientSocket, SFML &app) {
    while (1) {
        std::string message = clientSocket.receive();
        if (message.empty()) {
            std::cerr << "Server closed the connection." << std::endl;
            break;
        }

        if (message == "left\r\n")  {
            app.setCubePosition(100, 275);
        }
        if (message == "right\r\n") {
            app.setCubePosition(600, 275);
        }
        std::cout << "Message from server: " << message << "Size: " << message.length() << std::endl;
    }
}

int main(int ac, char **av) {
    Socket clientSocket;
    SFML app;

    try {
        int port = (ac > 1) ? std::stoi(av[1]) : 0;

        clientSocket.connectAddress("127.0.0.1", port);
        std::string message = clientSocket.receive();
        std::cout << "Message from server: " << message << std::endl;
    } catch (const std::exception &e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return -1;
    }

    std::thread receiveThread(receiveMessage, std::ref(clientSocket), std::ref(app));
    app.run();

    return 0;
}