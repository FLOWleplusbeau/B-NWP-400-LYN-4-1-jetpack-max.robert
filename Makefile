##
## EPITECH PROJECT, 2025
## jetpack
## File description:
## Makefile
##

CC	=	g++

CLIENT_NAME		=	jetpack_client

CLIENT_SRCS		=	client/src/main.cpp		\
					client/src/Client.cpp	\
					client/src/SFML.cpp		\
					client/src/MoveCommand.cpp		\
					shared/src/Socket.cpp	\
					shared/src/Packet.cpp	\
					shared/src/CommandFactory.cpp	\

CLIENT_FLAGS	=	-lsfml-graphics -lsfml-window -lsfml-system

SERVER_NAME 	=	jetpack_server

SERVER_SRCS		=	server/src/main.cpp		\
					server/src/Server.cpp	\
					server/src/ClientHandler.cpp	\
					shared/src/Socket.cpp	\
					shared/src/Packet.cpp	\
					shared/src/CommandFactory.cpp	\

SERVER_FLAGS	=

TEST_SRCS		=	tests/test_packet.cpp	\
					shared/src/Packet.cpp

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
	$(CC) $(TEST_SRCS) $(SRCS) -o $(TEST_BIN) $(TEST_FLAGS)
	./$(TEST_BIN) --verbose
	gcovr --exclude-throw-branches --exclude-unreachable-branches \
	-e ./ --txt-metric branch

re:	fclean	all
