#include "Bot.hpp"


int main(int ac, char **av)
{
    
    if (ac != 4)
    {
        std::cerr << "Error: you need this from : ./bot <Address of server> <Port> <Password>." << std::endl;
        return 1;
    }
    Bot bot;
    signal(SIGINT, Bot::signalHandler);
    signal(SIGTERM, Bot::signalHandler);
    signal(SIGPIPE, Bot::signalHandler);
    int port = std::atoi(av[2]);
    if (port <= 0 || port > 65535)
    {
        std::cerr << "Error: Invalid port number. Port must be between 1 and 65535." << std::endl;
        return 1;
    }
    if (std::strlen(av[3]) == 0)
    {
        std::cerr << "Error: Password cannot be empty." << std::endl;
        return 1;
    }
    if (std::strlen(av[1]) == 0)
    {
        std::cerr << "Error: Server address cannot be empty." << std::endl;
        return 1;
    }
    bot.prepareMOVIE();
    bot.prepareGAME();
    bot.prepareMUSICS();
    try
    {
        bot.Run(av[1], static_cast<short>(port), av[3]);

    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
    }
    
}