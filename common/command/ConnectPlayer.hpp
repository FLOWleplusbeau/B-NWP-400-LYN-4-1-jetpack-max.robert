/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** CommandConnectPlayer
*/

#ifndef COMMANDCONNECTPLAYER_HPP_
    #define COMMANDCONNECTPLAYER_HPP_

#include "Command.hpp"

    class CommandConnectPlayer : public Command {
        public:
            CommandConnectPlayer(Packet &packet);
            CommandConnectPlayer(int id);

            Packet getPacket() const override;
            void print(bool isSend) const override;
        protected:
            int _id;
    };

#endif /* !COMMANDCONNECTPLAYER_HPP_ */
