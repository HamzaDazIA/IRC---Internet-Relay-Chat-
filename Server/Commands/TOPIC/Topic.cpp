#include "Topic.hpp"

Topic::Topic() : Command()
{
    this->lower = "topic";
    this->upper = "TOPIC";
}

Topic::~Topic(){}

int Topic::execute(std::vector<std::string> commands,
                std::map<int, Client>::iterator &it_client)
{
    // Step 1: not my command
    if (commands[0] != this->upper && commands[0] != this->lower)
        return 1;

    // Step 2: not enough parameters
    if (commands.size() < 2)
    {
        std::string err = ERR_NEEDMOREPARAMS(it_client->second.getNickname(), "TOPIC");
        if (send(it_client->second.getFd(), err.c_str(), err.size(), 0) == -1)
            throw std::runtime_error("send() failed");
        return 0;
    }

    // Step 3: check channel name valid
    std::string channel = commands[1];
    if (channel.empty() || (channel[0] != '#' && channel[0] != '&'))
    {
        std::string err = ERR_BADCHANMASK(it_client->second.getNickname(), channel);
        if (send(it_client->second.getFd(), err.c_str(), err.size(), 0) == -1)
            throw std::runtime_error("send() failed");
        return 0;
    }

    // Step 4: check if channel exists
    std::map<std::string, Channel> &chan = this->server->getChannels();
    if (chan.find(channel) == chan.end())
    {
        std::string err = ERR_NOSUCHCHANNEL(it_client->second.getNickname(), channel);
        if (send(it_client->second.getFd(), err.c_str(), err.size(), 0) == -1)
            throw std::runtime_error("send() failed");
        return 0;
    }

    // Step 5: check if client is in channel
    Channel &currentChannel = chan[channel];
    if (!currentChannel.isMember(&it_client->second))
    {
        std::string err = ERR_NOTONCHANNEL(it_client->second.getNickname(), channel);
        if (send(it_client->second.getFd(), err.c_str(), err.size(), 0) == -1)
            throw std::runtime_error("send() failed");
        return 0;
    }

    // Step 6: view or change topic?
    if (commands.size() == 2)
    {
        // VIEW topic
        if (currentChannel.getTopic().empty())
        {
            std::string err = RPL_NOTOPIC(it_client->second.getNickname(), channel);
            if (send(it_client->second.getFd(), err.c_str(), err.size(), 0) == -1)
                throw std::runtime_error("send() failed");
        }
        else
        {
            std::string err = RPL_TOPIC(it_client->second.getNickname(), channel, currentChannel.getTopic());
            if (send(it_client->second.getFd(), err.c_str(), err.size(), 0) == -1)
                throw std::runtime_error("send() failed");
        }
        return 0;
    }

    // Step 7: check if allowed to change topic
    if (currentChannel.getTopicMode() && !currentChannel.isOperator(&it_client->second))
    {
        std::string err = ERR_CHANOPRIVSNEEDED(it_client->second.getNickname(), channel);
        if (send(it_client->second.getFd(), err.c_str(), err.size(), 0) == -1)
            throw std::runtime_error("send() failed");
        return 0;
    }

    // Step 8: change topic
    std::string newTopic = commands[2];
    if (newTopic[0] == ':')
        newTopic = newTopic.substr(1);
    currentChannel.setTopic(newTopic);

    // Step 9: broadcast topic change
    std::string topicMsg = ":" + it_client->second.getNickname()
                         + "!" + it_client->second.getUsername()
                         + "@" + it_client->second.getHostname()
                         + " TOPIC " + channel
                         + " :" + newTopic + "\r\n";
    broadcastToChannel(currentChannel.getMembers(), topicMsg);

    return 0;
}
void Topic::broadcastToChannel(std::map<int, Client*>& members, std::string message)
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