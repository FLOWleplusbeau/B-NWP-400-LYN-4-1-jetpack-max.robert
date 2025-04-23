/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** CommandMap
*/

#ifndef COMMAND_MAP_HPP_
#define COMMAND_MAP_HPP_

#include "Command.hpp"
#include "../Packet.hpp"
#include <string>

class CommandMap : public Command {
    public:
        CommandMap(Packet &packet);
        CommandMap(int width, int height, const std::string &mapContent);
        ~CommandMap() override = default;

        int getWidth() const;
        int getHeight() const;
        const std::string &getMapContent() const;

        void setWidth(int width);
        void setHeight(int height);
        void setMapContent(const std::string &mapContent);

        Packet getPacket() const override;
        void print(bool isSend) const override;
    private:
        int _width;
        int _height;
        std::string _mapContent;
};

#endif /* !COMMAND_MAP_HPP_ */