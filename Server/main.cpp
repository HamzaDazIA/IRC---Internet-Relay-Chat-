#include "Server.hpp"

int main(int ac, char **av)
{
    if (ac != 3)
    {
        std::cerr << "Error : you need enter this forme -> \"/ircserv <port> <password> \" " << std::endl; 
        return 1;
    }
    char *end;
    long long l_port  = strtoll(av[1], &end, 10);
    if (*end != '\0'|| l_port >= 65536 || l_port < 0)
    {
        std::cerr << "Error : The port number is not valide " << std::endl;
        return 1;
    }

    if (strlen(av[2]) == 0)
    {
        std::cerr << "Error : Password cannot be empty " << std::endl;
        return 1;
    }
    
    signal(SIGPIPE, SIG_IGN);
    try
    {
        Server server(static_cast<short> (l_port), av[2]);
        server.run();
    }
    
    catch(const std::exception& e)
    {
        std::cerr << e.what() << std::endl;
        return 1;
    }
    std::cout << "Server is shutting down gracefully." << std::endl;
    return 0;
}