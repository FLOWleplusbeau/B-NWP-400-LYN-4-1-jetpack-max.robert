##
## EPITECH PROJECT, 2025
## jetpack
## File description:
## Makefile
##

CC	=	g++
CXXFLAGS = -std=c++17

CLIENT_NAME		=	jetpack_client

CLIENT_SRCS		=	client/main.cpp							\
					client/Client.cpp						\
					client/graphics/SFML.cpp				\
					client/graphics/PlayerGraphic.cpp		\
					client/graphics/CoinGraphic.cpp			\
					client/graphics/TrapGraphic.cpp			\
					common/Tile.cpp							\
					common/state/GameState.cpp				\
					common/state/PlayerState.cpp			\
					common/command/ConnectPlayer.cpp 		\
					common/command/Map.cpp					\
					common/command/Move.cpp					\
					common/command/SetId.cpp				\
					common/command/Ready.cpp				\
					common/command/Start.cpp				\
					common/command/Speed.cpp				\
					common/command/Coin.cpp					\
					common/command/Dead.cpp					\
					common/command/End.cpp					\
					client/command/ConnectPlayer.cpp		\
					client/command/Move.cpp					\
					client/command/Map.cpp					\
					client/command/SetId.cpp				\
					client/command/Ready.cpp				\
					client/command/Start.cpp				\
					client/command/Speed.cpp				\
					client/command/Coin.cpp					\
					client/command/Dead.cpp					\
					client/command/End.cpp					\
					common/Socket.cpp						\
					common/Packet.cpp						\
					common/PacketArena.cpp					\

CLIENT_FLAGS	=	-lsfml-graphics -lsfml-window -lsfml-system ${CXXFLAGS}

SERVER_NAME 	=	jetpack_server

SERVER_SRCS		=	server/main.cpp							\
					server/Server.cpp						\
					server/ClientHandler.cpp				\
					common/Tile.cpp							\
					common/state/GameState.cpp				\
					common/state/PlayerState.cpp			\
					common/command/ConnectPlayer.cpp 		\
					common/command/Map.cpp					\
					common/command/Move.cpp					\
					common/command/SetId.cpp				\
					common/command/Ready.cpp				\
					common/command/Start.cpp				\
					common/command/Speed.cpp				\
					common/command/Coin.cpp					\
					common/command/Dead.cpp					\
					common/command/End.cpp					\
					server/command/ConnectPlayer.cpp		\
					server/command/Move.cpp					\
					server/command/Map.cpp					\
					server/command/SetId.cpp				\
					server/command/Ready.cpp				\
					server/command/Speed.cpp				\
					common/Socket.cpp						\
					common/Packet.cpp						\
					common/PacketArena.cpp					\

SERVER_FLAGS	=	${CXXFLAGS}

TEST_SRCS		=	tests/test_packet.cpp		\
					common/Packet.cpp

TEST_BIN		=	test_bin

TEST_FLAGS		=	-lcriterion --coverage

all:	client	server

client:	$(CLIENT_SRCS)
	$(CC) $(CLIENT_SRCS) -o $(CLIENT_NAME) $(CLIENT_FLAGS)

server:	$(SERVER_SRCS)
	$(CC) $(SERVER_SRCS) -o $(SERVER_NAME) $(SERVER_FLAGS)

clean:
	rm	-f	$(OBJ)
	rm -f  $(TEST_BIN)
	rm -f  $(TEST_BIN)*

fclean:	clean
	rm -f  $(CLIENT_NAME)
	rm -f  $(SERVER_NAME)

tests_run:
	$(CC) $(TEST_SRCS) $(SRCS) -o $(TEST_BIN) $(TEST_FLAGS) ${CXXFLAGS}
	./$(TEST_BIN) --verbose
	gcovr --exclude-throw-branches --exclude-unreachable-branches \
	-e ./ --txt-metric branch

re:	fclean	all

.PHONY: all client server clean fclean tests_run re
