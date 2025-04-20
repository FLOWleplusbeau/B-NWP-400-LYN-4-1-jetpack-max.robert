/*
** EPITECH PROJECT, 2025
** bs
** File description:
** main
*/

#include "Server.hpp"
#include <iostream>
#include <string>
#include <cstring>

void printUsage(const char* programName)
{
    std::cerr << "Usage: " << programName << " -p <port> -m <map> [-d]" << std::endl;
    std::cerr << "  -p <port>   Port number to listen on" << std::endl;
    std::cerr << "  -m <map>    Path to the map file" << std::endl;
    std::cerr << "  -d          Optional debug mode" << std::endl;
}

int main(int ac, char **av) {
    if (ac < 5) {
        printUsage(av[0]);
        return 84;
    }
    int port = -1;
    std::string mapPath;
    bool debugMode = false;

    for (int i = 1; i < ac; ++i) {
        if (strcmp(av[i], "-p") == 0 && i + 1 < ac) {
            port = std::atoi(av[i + 1]);
            i++;
        } else if (strcmp(av[i], "-m") == 0 && i + 1 < ac) {
            mapPath = av[i + 1];
            i++;
        } else if (strcmp(av[i], "-d") == 0) {
            debugMode = true;
        } else {
            printUsage(av[0]);
            return 84;
        }
    }
    if (port <= 0 || mapPath.empty()) {
        printUsage(av[0]);
        return 84;
    }
    try {
        Server server(port, mapPath, debugMode);
        if (debugMode)
            std::cout << "Starting server in debug mode on port " << port << " with map " << mapPath << std::endl;
        server.serverLoop();
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 84;
    }
    return 0;
}
