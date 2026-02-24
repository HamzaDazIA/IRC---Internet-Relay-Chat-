

SRC =  Server/main.cpp Client/Client.cpp Server/Server.cpp helper_functions/help.cpp Server/Commands/PASS/Pass.cpp Server/Commands/NICK/Nick.cpp Server/Commands/USER/User.cpp Server/Commands/Command.cpp 
NAME = DEmoserver
OBJ = $(SRC:.cpp=.o)
CXX = c++
CXXFLAGS = -Wall -Wextra -Werror -std=c++98
RM = rm -f

%.o: %.cpp 
	$(CXX) $(CXXFLAGS) -c $< -o $@

all: $(NAME)

$(NAME): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $(NAME) $(OBJ)

clean:
	$(RM) $(OBJ)

fclean: clean
	$(RM) $(NAME)

re: fclean all

run : fclean all
	./$(NAME) 8080 pas $(make clean)