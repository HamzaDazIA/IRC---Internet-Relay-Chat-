#include "Join.hpp"
#include "../../Server.hpp"
#include "../../../channel/channel.hpp"

Join::Join() : Command()
{
    this->upper = "JOIN";
    this->lower = "join";
}
Join::~Join() {}

int Join::execute(std::vector<std::string> commands, std::map<int, Client>::iterator &it_client)
{
    std::cout << "JOIN execute called with: " << commands[0] << std::endl;
// not my command
    if (commands[0] != this->upper && commands[0] != this->lower)
        return 1;
    std::cout << "JOIN command recognized!" << std::endl;
// not enough parameters
    if (commands.size() < 2)
    {
         std::string err = ":server 461 "
                    + it_client->second.getNickname()
                    + " JOIN :Not enough parameters\r\n";
        if (send(it_client->second.getFd(), err.c_str(), err.size(), 0) == -1)
            throw std::runtime_error("send() failed");
        return 0;
    }
// channel name invalid
    std::string channel = commands[1];
    if (channel[0] != '#' && channel[0] != '&')
    {
        std::string err = ":server 476 "
                    + it_client->second.getNickname()
                    + " :Bad Channel Mask\r\n";
        if (send(it_client->second.getFd(), err.c_str(), err.size(), 0) == -1)
            throw std::runtime_error("send() failed");
        return 0;// ← my command, handled
    }
    std::map<std::string, Channel>& channels = this->server->getChannels();
    // channels[channel].addOperator(&it_client->second); // Assuming addOperator is a method of Channel
    if (channel.empty())
    {
        // Handle the case where the channel name is empty
        std::string err = ":server 403 "
                    + it_client->second.getNickname()
                    + " " + channel + " :No such channel\r\n";
        if (send(it_client->second.getFd(), err.c_str(), err.size(), 0) == -1)
            throw std::runtime_error("send() failed");
        return 0;
    }
    if (channels.find(channel) == channels.end())
    {
        Channel new_channel;
        new_channel.setName(channel);
        channels[channel] = new_channel;
    }
    channels[channel].addOperator(&it_client->second); // Assuming addOperator is a method of Channel
    if (channels[channel].isMember(&it_client->second))
    {
        std::string err = ERR_USERONCHANNEL(it_client->second.getNickname(), channel);
        if (send(it_client->second.getFd(), err.c_str(), err.size(), 0) == -1)
            throw std::runtime_error("send() failed");
        return 0;
    }
    return 0;// ← my command, handled
}
