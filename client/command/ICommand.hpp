/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** ICommand
*/

#ifndef ICOMMAND_HPP_
    #define ICOMMAND_HPP_

#include "../SFML.hpp"

class ICommand {
    public:
        virtual ~ICommand() = default;
        virtual void applyClient(SFML &a) = 0;
};

#endif /* !ICOMMAND_HPP_ */
