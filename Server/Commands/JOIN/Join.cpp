#include "Join.hpp"

Join::Join() : Command()
{
    this->upper = "JOIN";
    this->lower = "join";
}
Join::~Join() {}

int Join::execute(std::vector<std::string> commands, std::map<int, Client>::iterator &it_client)
{
    if (commands[0] != this->upper && commands[0] != this->lower)
        return 0;
    if (commands.size() < 2)
    {
         std::string err = ":server 461 " 
                    + it_client->second.getNickname() 
                    + " JOIN :Not enough parameters\r\n";
        if (send(it_client->second.getFd(), err.c_str(), err.size(), 0) == -1)
            throw std::runtime_error("send() failed");
        return 1;
    }

    std::string channel = commands[1];
    if (channel[0] != '#' && channel[0] != '&')
    {
        std::string err = ":server 476 " 
                    + it_client->second.getNickname() 
                    + " :Bad Channel Mask\r\n";
        if (send(it_client->second.getFd(), err.c_str(), err.size(), 0) == -1)
            throw std::runtime_error("send() failed");
        return 1;
    }
    return 1;
}
