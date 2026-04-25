#include "Invite.hpp"

Invite::Invite() {}
Invite::~Invite() {}


// When storing and looking up channels:

int Invite::execute(std::vector<std::string> cmd,
                    std::map<int, Client>::iterator &it_client)
{
    if (cmd.empty() || (cmd[0] != "INVITE" && cmd[0] != "invite"))
        return -1;

    if (cmd.size() < 3)
    {
        std::string err = ERR_NEEDMOREPARAMS(
            it_client->second.getNickname(), "INVITE");
        if ( send(it_client->second.getFd(), err.c_str(), err.size(), 0) < 0 )
        {
            throw std::runtime_error("Error sending ERR_NEEDMOREPARAMS to client.");
        }           
        return 0;
    }

    std::string nick = cmd[1];
    std::string channelName = cmd[2];

std::map<std::string, Channel>& channels = server->getChannels();
    // ❌ channel not found
    if (channels.find(channelName) == channels.end())
    {
        std::string err = ERR_NOSUCHCHANNEL(
            it_client->second.getNickname(), channelName);
        if (send(it_client->second.getFd(), err.c_str(), err.size(), 0) < 0)
        {
            throw std::runtime_error("Error sending ERR_NOSUCHCHANNEL to client.");
        }
        return 0;
    }

    Channel &channel = channels[channelName];
    // ❌ target client
    Client *target = server->getClientByNick(nick);
    if (!target)
    {
        std::string err = ERR_NOSUCHNICK(
            it_client->second.getNickname(), nick);
        if (send(it_client->second.getFd(), err.c_str(), err.size(), 0) < 0)
        {
            throw std::runtime_error("Error sending ERR_NOSUCHNICK to client.");
        }
        return 0;
    }

    // ❌ already member
    if (channel.isMember(target))
    {
        std::string err = ERR_USERONCHANNEL(
            it_client->second.getNickname(), nick, channelName);
        if (send(it_client->second.getFd(), err.c_str(), err.size(), 0) < 0)
        {
            throw std::runtime_error("Error sending ERR_USERONCHANNEL to client.");
        }
        return 0;
    }

    // ❌ invite-only check
    if (channel.isInviteOnly() && !channel.isOperator(&it_client->second))
    {
        std::string err = ERR_CHANOPRIVSNEEDED(
            it_client->second.getNickname(), channelName);
        if (send(it_client->second.getFd(), err.c_str(), err.size(), 0) < 0)
        {
            throw std::runtime_error("Error sending ERR_CHANOPRIVSNEEDED to client.");
        }
        return 0;
    }

    // ✅ add to invited list
    channel.getInvited()[target->getFd()] = target;

    // 📩 send to target
    std::string inviteMsg =
        ":" + it_client->second.getNickname() + "!" +
        it_client->second.getUsername() + "@" + it_client->second.getHostname() +
        " INVITE " + nick + " :" + channelName + "\r\n";

    if (send(target->getFd(), inviteMsg.c_str(), inviteMsg.size(), 0) < 0)
    {
        throw std::runtime_error("Error sending INVITE message to target client.");
    }

    // 📤 reply to inviter
    std::string reply =
        ":ft_irc.1337 341 " + it_client->second.getNickname() +
        " " + nick + " " + channelName + "\r\n";

    if (send(it_client->second.getFd(), reply.c_str(), reply.size(), 0) < 0)
    {
        throw std::runtime_error("Error sending 341 reply to inviter.");
    }

    return 0;
}
