NAME    = DEmoserver
SRC     = Server/main.cpp \
            Client/Client.cpp \
            Server/Server.cpp \
            helper_functions/help.cpp \
            Server/Commands/PASS/Pass.cpp \
            Server/Commands/NICK/Nick.cpp \
            Server/Commands/USER/User.cpp \
            Server/Commands/Command.cpp \
            Server/Commands/JOIN/Join.cpp \
            channel/channel.cpp\
            Server/Commands/PRIVMSG/PrivMsg.cpp\
             Server/Commands/KICK/Kick.cpp\
            Server/Commands/MODE/Mode.cpp\
            Server/Commands/TOPIC/Topic.cpp\
            Server/Commands/INVITE/Invite.cpp



HEADERS = Client/Client.hpp \
            Server/Server.hpp \
            helper_functions/help.hpp \
            Server/Commands/Command.hpp \
            Server/Commands/PASS/Pass.hpp \
            Server/Commands/NICK/Nick.hpp \
            Server/Commands/USER/User.hpp \
            Server/Commands/JOIN/Join.hpp \
            Server/Commands/PRIVMSG/PrivMsg.hpp\
             Server/Commands/KICK/Kick.hpp\
            channel/channel.hpp\
            Server/errorServer.hpp\
            Server/Commands/MODE/Mode.hpp\
            Server/Commands/INVITE/Invite.hpp\
            Server/Commands/TOPIC/Topic.hpp\

OBJ      = $(SRC:.cpp=.o)
CXX      = c++
CXXFLAGS = -Wall -Wextra -Werror -std=c++98 #-fsanitize=address
RM       = rm -f

.PHONY: all clean fclean re run

# ← recompile if any .hpp changes
%.o: %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

all: $(NAME)

$(NAME): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $(NAME) $(OBJ)

clean:
	$(RM) $(OBJ)

fclean: clean
	$(RM) $(NAME)

re: fclean all

run: fclean all
	./$(NAME) 8000  ps
