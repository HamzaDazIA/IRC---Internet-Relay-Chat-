NAME          = ircserv
BONUS_NAME    = bot

SRC           = Server/main.cpp \
                Client/Client.cpp \
                Server/Server.cpp \
                helper_functions/help.cpp \
                Server/Commands/PASS/Pass.cpp \
                Server/Commands/NICK/Nick.cpp \
                Server/Commands/USER/User.cpp \
                Server/Commands/Command.cpp \
                Server/Commands/JOIN/Join.cpp \
                channel/channel.cpp \
                Server/Commands/PRIVMSG/PrivMsg.cpp \
                Server/Commands/KICK/Kick.cpp \
                Server/Commands/MODE/Mode.cpp \
                Server/Commands/INVITE/Invite.cpp \
                Server/Commands/TOPIC/Topic.cpp

SRC_BONUS     = Bonus/Bot.cpp \
                Bonus/main.cpp \
                helper_functions/help.cpp

HEADERS       = Client/Client.hpp \
                Server/Server.hpp \
                helper_functions/help.hpp \
                Server/Commands/Command.hpp \
                Server/Commands/PASS/Pass.hpp \
                Server/Commands/NICK/Nick.hpp \
                Server/Commands/USER/User.hpp \
                Server/Commands/JOIN/Join.hpp \
                Server/Commands/PRIVMSG/PrivMsg.hpp \
                Server/Commands/KICK/Kick.hpp \
                channel/channel.hpp \
                Server/errorServer.hpp \
                Server/Commands/MODE/Mode.hpp \
                Server/Commands/INVITE/Invite.hpp \
                Server/Commands/TOPIC/Topic.hpp

HEADERS_BONUS = Bonus/Bot.hpp \
                helper_functions/help.hpp

OBJ           = $(SRC:.cpp=.o)
OBJ_BONUS     = $(SRC_BONUS:.cpp=.o)

CXX           = c++
CXXFLAGS      = -Wall -Wextra -Werror -std=c++98  -fsanitize=address
RM            = rm -f

all: $(NAME)

$(NAME): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $(NAME) $(OBJ)

%.o: %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

bonus: $(BONUS_NAME)

$(BONUS_NAME): $(OBJ_BONUS)
	$(CXX) $(CXXFLAGS) -o $(BONUS_NAME) $(OBJ_BONUS)

Bonus/%.o: Bonus/%.cpp $(HEADERS_BONUS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	$(RM) $(OBJ) $(OBJ_BONUS)

fclean: clean
	$(RM) $(NAME) $(BONUS_NAME)

re: fclean all bonus

run: fclean all
	./$(NAME) 8000 ps
