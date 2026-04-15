#include "Invite.hpp"

Invite::Invite() {}
Invite::~Invite() {}
std::string normalizeChannel(const std::string &name)
{
    std::string lower = name;
    std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
    return lower;
}

// When storing and looking up channels:

int Invite::execute(std::vector<std::string> cmd,
                    std::map<int, Client>::iterator &it_client)
{
    if (cmd.empty() || cmd[0] != "INVITE")
        return -1;

    if (cmd.size() < 3)
    {
        std::string err = ERR_NEEDMOREPARAMS(
            it_client->second.getNickname(), "INVITE");
        send(it_client->second.getFd(), err.c_str(), err.size(), 0);
        return 0;
    }

    std::string nick = cmd[1];
    std::string channelName = cmd[2];

    std::map<std::string, Channel> &channels = server->getChannels();

    // ❌ channel not found
    if (channels.find(channelName) == channels.end())
    {
        std::string err = ERR_NOSUCHCHANNEL(
            it_client->second.getNickname(), channelName);
        send(it_client->second.getFd(), err.c_str(), err.size(), 0);
        return 0;
    }

    Channel &channel = channels[channelName];

    // ❌ target client
    Client *target = server->getClientByNick(nick);
    if (!target)
    {
        std::string err = ERR_NOSUCHNICK(
            it_client->second.getNickname(), nick);
        send(it_client->second.getFd(), err.c_str(), err.size(), 0);
        return 0;
    }

    // ❌ already member
    if (channel.isMember(target))
    {
        std::string err = ERR_USERONCHANNEL(
            it_client->second.getNickname(), channelName);
        send(it_client->second.getFd(), err.c_str(), err.size(), 0);
        return 0;
    }

    // ❌ invite-only check
    if (channel.isInviteOnly() && !channel.isOperator(&it_client->second))
    {
        std::string err = ERR_CHANOPRIVSNEEDED(
            it_client->second.getNickname(), channelName);
        send(it_client->second.getFd(), err.c_str(), err.size(), 0);
        return 0;
    }

    // ✅ add to invited list
    // channel.getInvited().push_back(target);

    // 📩 send to target
    std::string inviteMsg =
        ":" + it_client->second.getNickname() +
        " INVITE " + nick + " :" + channelName + "\r\n";

    send(target->getFd(), inviteMsg.c_str(), inviteMsg.size(), 0);

    // 📤 reply to inviter
    std::string reply =
        ":server 341 " + it_client->second.getNickname() +
        " " + nick + " " + channelName + "\r\n";

    send(it_client->second.getFd(), reply.c_str(), reply.size(), 0);

    return 0;
}
