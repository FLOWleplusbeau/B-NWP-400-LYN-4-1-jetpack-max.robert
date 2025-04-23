/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** Speed
*/

#ifndef COMMAND_SPEED_HPP_
    #define COMMAND_SPEED_HPP_


    #include "Command.hpp"
    #include "../../common/Packet.hpp"
    
    class CommandSpeed : public Command {
        public:
            CommandSpeed(Packet &packet);
            CommandSpeed(int id, float speed, int jumpacking);
        
            Packet getPacket() const override;
            void print(bool isSend) const override;
        protected:
            int _id;
            float   _speed;
            int     _jumpacking;
    };
    

#endif /* !COMMAND_SPEED_HPP_ */
