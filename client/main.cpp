/*
** EPITECH PROJECT, 2025
** bs
** File description:
** main.cpp
*/

#include <iostream>
#include <string>
#include <cstring>
#include "Client.hpp"

void printUsage(const char* programName)
{
    std::cerr << "Usage: " << programName << " -h <ip> -p <port> [-d]" << std::endl;
    std::cerr << "  -h <ip>     Server IP address to connect to" << std::endl;
    std::cerr << "  -p <port>   Server port to connect to" << std::endl;
    std::cerr << "  -d          Optional debug mode" << std::endl;
}

int main(int ac, char **av)
{
    if (ac < 5) {
        printUsage(av[0]);
        return 84;
    }

    std::string address;
    int port = -1;
    bool debugMode = false;

    for (int i = 1; i < ac; ++i) {
        if (strcmp(av[i], "-h") == 0 && i + 1 < ac) {
            address = av[i + 1];
            i++;
        } else if (strcmp(av[i], "-p") == 0 && i + 1 < ac) {
            port = std::stoi(av[i + 1]);
            i++;
        } else if (strcmp(av[i], "-d") == 0) {
            debugMode = true;
        } else {
            printUsage(av[0]);
            return 84;
        }
    }
    if (port <= 0 || address.empty()) {
        printUsage(av[0]);
        return 84;
    }
    try {
        Client client(address, port, debugMode);
        if (debugMode)
            std::cout << "Starting client in debug mode, connecting to " << address << ":" << port << std::endl;
        if (client.run() == -1)
            return 84;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 84;
    }
    return 0;
}
