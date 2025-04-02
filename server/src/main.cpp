/*
** EPITECH PROJECT, 2025
** bs
** File description:
** main
*/

#include "../include/Server.hpp"

int main(int ac, char **av) {
    Server server(std::atoi(av[1]));
    server.serverLoop();
    return 0;
}