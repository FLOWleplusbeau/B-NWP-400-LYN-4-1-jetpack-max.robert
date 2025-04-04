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
#include "../include/Client.hpp"

// void receiveMessage(Socket &clientSocket, SFML &app) {
//     while (1) {
//         std::string message = clientSocket.receive();
//         if (message.empty()) {
//             std::cerr << "Server closed the connection." << std::endl;
//             break;
//         }

//         if (message == "left\r\n")  {
//             app.setCubePosition(100, 275);
//         }
//         if (message == "right\r\n") {
//             app.setCubePosition(600, 275);
//         }
//         std::cout << "Message from server: " << message << "Size: " << message.length() << std::endl;
//     }
// }

// int main(int ac, char **av) {
//     Socket clientSocket;
//     SFML app;


//     std::thread receiveThread(receiveMessage, std::ref(clientSocket), std::ref(app));
//     app.run();

//     return 0;
// }

int main(int ac, char **av)
{
    if (ac != 3) {
        std::cerr << "Usage: " << av[0] << " <address> <port>" << std::endl;
        return 84;
    }

    Client client;
    std::string address = av[1];
    int port = std::stoi(av[2]);
    if (client.connectServer(address, port) == -1) {
        std::cerr << "Failed to connect to server." << std::endl;
        return 84;
    }
    if (client.run() == -1)
        return 84;
    return 0;
}