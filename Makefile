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
           channel/channel.cpp \
           Server/Commands/MODE/mode.cpp \
           Server/Commands/INVITE/invite.cpp

HEADERS = Client/Client.hpp \
          Server/Server.hpp \
          helper_functions/help.hpp \
          Server/Commands/Command.hpp \
          Server/Commands/PASS/Pass.hpp \
          Server/Commands/NICK/Nick.hpp \
          Server/Commands/USER/User.hpp \
          Server/Commands/JOIN/Join.hpp \
          Server/Commands/MODE/mode.hpp \
          Server/Commands/INVITE/invite.hpp

OBJ      = $(SRC:.cpp=.o)
CXX      = c++
CXXFLAGS = -Wall -Wextra -Werror -std=c++98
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
	./$(NAME) 8080 ps
