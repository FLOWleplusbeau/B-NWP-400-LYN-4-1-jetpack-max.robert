/*
** EPITECH PROJECT, 2025
** bs
** File description:
** main.cpp
*/

#include <iostream>
#include "../include/Client.hpp"


int main(int ac, char **av)
{
    if (ac != 3) {
        std::cerr << "Usage: " << av[0] << " <address> <port>" << std::endl;
        return 84;
    }

    int port = std::stoi(av[2]);
    std::string address = av[1];
    Client client(address, port);
    if (client.run() == -1)
        return 84;
    return 0;
}