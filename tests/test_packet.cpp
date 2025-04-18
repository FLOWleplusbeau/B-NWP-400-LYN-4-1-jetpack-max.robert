/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-jetpack-max.robert
** File description:
** test_packet
*/

#include <criterion/criterion.h>
#include <string>
#include "../common/Packet.hpp"


Test(Packet, packet_write_read_number_42)
{
    Packet p;
    p.writeInt(42);
    cr_assert_eq(p.readInt(), 42);
}

Test(Packet, packet_write_read_number_256)
{
    Packet p;
    p.writeInt(256);
    cr_assert_eq(p.readInt(), 256);
}

Test(Packet, packet_write_read_number_big)
{
    Packet p;
    p.writeInt(10000000);
    cr_assert_eq(p.readInt(), 10000000);
}

Test(Packet, packet_write_read_string)
{
    Packet p;
    p.writeString("Hello World !");
    cr_assert_eq(p.readString(), "Hello World !");
}

Test(Packet, packet_write_read_float)
{
    Packet p;
    p.writeFloat(666.666);
    float value = p.readFloat();
    bool isEqual = (std::abs(value - 666.666) < 0.0001);
    cr_assert(isEqual);
}

Test(Packet, packet_from_string)
{
    std::string str = "cb";
    Packet p(str);
    int value = p.readInt();
    cr_assert_eq(value, 99);
}