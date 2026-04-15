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
    Channel& ch = channels[channel];
    if (ch.isInviteOnly() && !ch.isInvited(&it_client->second))
    {
        std::string err = ERR_INVITEONLYCHAN(
            it_client->second.getNickname(), channel);
        send(it_client->second.getFd(), err.c_str(), err.size(), 0);
        return 0;
    }
    Channel& chan = channels[channel];
    if (chan.isKeyProtected())
    {
        if (commands.size() < 3 || commands[2] != chan.getKey())
        {
            std::string err = ERR_BADCHANNELKEY(
                it_client->second.getNickname(), channel);
            send(it_client->second.getFd(), err.c_str(), err.size(), 0);
            return 0;
        }
    }
    Channel& chann = channels[channel];
    if (chann.getUserLimit() > 0 &&
    chann.getMembers().size() >= (size_t)chann.getUserLimit())
    {
        std::string err = ERR_CHANNELISFULL(
            it_client->second.getNickname(), channel);
        send(it_client->second.getFd(), err.c_str(), err.size(), 0);
        return 0;
    }
    Channel& channe = channels[channel];
        if (channe.isInviteOnly() && !channe.isInvited(&it_client->second))
        {
            std::string err = ERR_INVITEONLYCHAN(
                it_client->second.getNickname(), channel);
            send(it_client->second.getFd(), err.c_str(), err.size(), 0);
            return 0;
        }
    // 1️⃣ check already member
        if (ch.isMember(&it_client->second))
        {
            std::string err = ERR_USERONCHANNEL(
                it_client->second.getNickname(), channel);
            send(it_client->second.getFd(), err.c_str(), err.size(), 0);
            return 0;
        }

    // 2️⃣ إلا أول واحد → operator
    if (ch.getMembers().empty())
        ch.addOperator(&it_client->second);

    // 3️⃣ add member
    ch.addMember(&it_client->second);
//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    std::map<std::string, Channel>& channels1 = this->server->getChannels();

std::cout << "------ ALL channels1 ------" << std::endl;

std::map<std::string, Channel>::iterator it = channels1.begin();
while (it != channels1.end())
{
    std::cout << "Channel name: " << it->first << std::endl;
    std::cout << "Members count: " << it->second.getMembers().size() << std::endl;
    std::cout << "Operators count: " << it->second.getOperators().size() << std::endl;

    std::cout << "Members: ";
    std::map<int, Client*>::iterator m = it->second.getMembers().begin();
    while (m != it->second.getMembers().end())
    {
        std::cout << m->second->getNickname() << " ";
        ++m;
    }
    std::cout << std::endl;

    std::cout << "Operators: ";
    std::map<int, Client*>::iterator o = it->second.getOperators().begin();
    while (o != it->second.getOperators().end())
    {
        std::cout << o->second->getNickname() << " ";
        ++o;
    }
    std::cout << std::endl;

    std::cout << "--------------------------" << std::endl;
    ++it;
}
    return 0;// ← my command, handled
}
