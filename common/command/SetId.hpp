/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** CommandSetId
*/

#ifndef COMMANDSETID_HPP_
    #define COMMANDSETID_HPP_

#include "Command.hpp"

class CommandSetId : public Command {
    public:
        CommandSetId(Packet &packet);
        CommandSetId(int id);

        Packet getPacket() const override;
        void print(bool isSend) const override;
    protected:
        int _id;
};

#endif /* !COMMANDSETID_HPP_ */
