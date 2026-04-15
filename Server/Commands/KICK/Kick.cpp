#include "Kick.hpp"
#include "../../Server.hpp"
#include "../../../channel/channel.hpp"

Kick::Kick() : Command()
{
    this->upper = "KICK";
    this->lower = "kick";
}

Kick::~Kick(){}

int Kick::execute(std::vector<std::string> commands, std::map<int, Client>::iterator &it_client)
{
    if (commands[0] != this->upper && commands[0] != this->lower)
        return 1;

    if (commands.size() < 3)
    {
        std::string err = ":server 461 "
                        + it_client->second.getNickname()
                        + " KICK :Not enough parameters\r\n";
        if (send(it_client->second.getFd(), err.c_str(), err.size(), 0) == -1)
            throw std::runtime_error("send() failed");
        return 0;
    }
    std::vector<std::string>channel_to_Kick = spliter(commands[1]);
    for (size_t i = 0; i < channel_to_Kick.size(); i++)
    {
        std::string channel = channel_to_Kick[i];
        if (channel.empty() || (channel[0] != '#' && channel[0] != '&'))
        {
            std::string err = ":server 476 "
                            + it_client->second.getNickname()
                            + " :Bad Channel Mask\r\n";
            if (send(it_client->second.getFd(), err.c_str(), err.size(), 0) == -1)
                throw std::runtime_error("send() failed");
            continue;
        }
        std::map<std::string, Channel>& chan = this->server->getChannels();
        if (chan.find(channel) == chan.end()){
            std::string err = ERR_NOSUCHCHANNEL(it_client->second.getNickname(), channel);
            if (send(it_client->second.getFd(), err.c_str(), err.size(), 0) == -1)
                throw std::runtime_error("send() failed");
            continue;
        }
        Channel &currentChan = chan[channel];
        if (!currentChan.isOperator(&it_client->second)) {
            std::string err = ERR_CHANOPRIVSNEEDED(it_client->second.getNickname(), channel);
            send(it_client->second.getFd(), err.c_str(), err.size(), 0);
            continue; 
        }
    }
    return 0;
}

std::vector<std::string> Kick::spliter(std::string input) {
    std::vector<std::string> result;

    size_t start = 0;
    size_t pos;

    while ((pos = input.find(',', start)) != std::string::npos) {
        result.push_back(input.substr(start, pos - start));
        start = pos + 1;
    }

    // add last part
    result.push_back(input.substr(start));

    return result;
}
void Kick::broadcastToChannel(std::map<int, Client*>& members, std::string message)
{
    std::map<int, Client*>::iterator it;
    for (it = members.begin(); it != members.end(); it++)
    {
        if (send(it->second->getFd(),
                message.c_str(),
                message.size(),
                0) == -1)
            throw std::runtime_error("send() failed");
    }
}
