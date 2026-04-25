#include "Join.hpp"
#include "../../Server.hpp"
#include "../../../channel/channel.hpp"

Join::Join() : Command()
{
    this->upper = "JOIN";
    this->lower = "join";
}

Join::~Join() {}

int Join::execute(std::vector<std::string> commands,
                  std::map<int, Client>::iterator &it_client)
{
    int flag = 1;
    // Step 1: not my command
    if (commands[0] != this->upper && commands[0] != this->lower)
        return 1;
    if (commands.size() == 2 && commands[1] == "0")
    {
        this->server->removeClientFromAllChannels(it_client);
        return 0;
    }
    // Step 2: not enough parameters
    if (commands.size() < 2)
    {
        std::string err = ":server 461 " + it_client->second.getNickname() + " JOIN :Not enough parameters\r\n";
        if (send(it_client->second.getFd(), err.c_str(), err.size(), 0) == -1)
            throw std::runtime_error("send() failed");
        return 0;
    }

    // Step 3: check channel name valid
    std::vector<std::string> channel_to_join = spliter(commands[1]);
    std::vector<std::string> keys;

    if (commands.size() >= 3)
        keys = spliter(commands[2]);
    for (size_t i = 0; i < channel_to_join.size(); i++)
    {
        std::string channel = channel_to_join[i];
        std::string key = "";

        if (i < keys.size())
            key = keys[i];

        // if (!key.empty())
        // {

        // }
        if (channel.empty() || (channel[0] != '#' && channel[0] != '&'))
        {
            std::string err = ":server 476 " + it_client->second.getNickname() + " :Bad Channel Mask\r\n";
            if (send(it_client->second.getFd(), err.c_str(), err.size(), 0) == -1)
                throw std::runtime_error("send() failed");
            continue;
        }

        // Step 4: find or create channel
        std::map<std::string, Channel> &channels = this->server->getChannels();
        if (channels.find(channel) == channels.end())
        {
            Channel new_channel;
            new_channel.setName(channel);
            if (!key.empty())
                new_channel.setKey(key, flag);

            channels[channel] = new_channel;
        }

        Channel &ch = channels[channel];
        if (ch.isInviteOnly() && !ch.isInvited(&it_client->second))
        {
            std::string err = ERR_INVITEONLYCHAN(
                it_client->second.getNickname(), channel);
            send(it_client->second.getFd(), err.c_str(), err.size(), 0);
            return 0;
        }

        Channel &chan = channels[channel];
        if (!chan.isInvited(&it_client->second) && ((chan.isKeyProtected() && chan.getOperators().size() != 0) || (chan.isInviteOnly() && !chan.isInvited(&it_client->second))))
        {
            if (commands.size() < 3 || key != chan.getKey())
            {
                std::string err = ERR_BADCHANNELKEY(
                    it_client->second.getNickname(), channel);
                send(it_client->second.getFd(), err.c_str(), err.size(), 0);
                return 0;
            }
        }

        Channel &chann = channels[channel];
        if (!chann.isInvited(&it_client->second) && chann.getUserLimit() > 0 &&
            chann.getMembers().size() >= (size_t)chann.getUserLimit())
        {
            std::string err = ERR_CHANNELISFULL(
                it_client->second.getNickname(), channel);
            send(it_client->second.getFd(), err.c_str(), err.size(), 0);
            return 0;
        }

        // لتحت ملي غادير ليه Join بنجاح، ماتنساش تمسح ليه الدعوة باش مايبقاش يدخل ديما فابور
        // ch.removeInvite(&it_client->second);
        // Step 5: check if already member
        if (channels[channel].isMember(&it_client->second))
        {
            std::string err = ERR_USERONCHANNEL(it_client->second.getNickname(), it_client->second.getNickname(), channel);
            if (send(it_client->second.getFd(), err.c_str(), err.size(), 0) == -1)
                throw std::runtime_error("send() failed");
            continue;
        }

        // Step 6: add client to channel
        channels[channel].addMember(&it_client->second);
        // Step 7: make first client operator FIRST
        if (channels[channel].getMembers().size() == 1)
            channels[channel].addOperator(&it_client->second);

        // msg1: send JOIN to joining client FIRST
        std::string msg1 = ":" + it_client->second.getNickname()
                        + "!" + it_client->second.getUsername()
                        + "@" + it_client->second.getHostname()
                        + " JOIN " + channel + "\r\n";
        send(it_client->second.getFd(), msg1.c_str(), msg1.size(), 0); // ← send to joining client first!

        // topic reply
if (channels[channel].getTopic().empty())
{
    std::string topicMsg = ":ft_irc.1337 331 "
                         + it_client->second.getNickname()
                         + " " + channel
                         + " :No topic is set\r\n";
    send(it_client->second.getFd(), topicMsg.c_str(), topicMsg.size(), 0);
}
else
{
    std::string topicMsg = ":ft_irc.1337 332 "
                         + it_client->second.getNickname()
                         + " " + channel
                         + " :" + channels[channel].getTopic() + "\r\n";
    send(it_client->second.getFd(), topicMsg.c_str(), topicMsg.size(), 0);
}


        // msg2: CHANNEL MODES
        std::string modes = "+t";
        if (channels[channel].isKeyProtected())
            modes += "k";
        if (channels[channel].getUserLimit() > 0)
            modes += "l";
        if (channels[channel].isInviteOnly())
            modes += "i";
        std::string msg2 = ":ft_irc.1337 324 "
                        + it_client->second.getNickname()
                        + " " + channel
                        + " " + modes + "\r\n";
        send(it_client->second.getFd(), msg2.c_str(), msg2.size(), 0);

        // msg3: NAMREPLY (353)
        std::string namesList = "";
        std::map<int, Client*>& members = channels[channel].getMembers();
        std::map<int, Client*>::iterator it;
        for (it = members.begin(); it != members.end(); it++)
        {
            if (channels[channel].isOperator(it->second))
                namesList += "@";
            namesList += it->second->getNickname() + " ";
        }
        std::string msg3 = ":ft_irc.1337 353 "
                        + it_client->second.getNickname()
                        + " = " + channel
                        + " :" + namesList + "\r\n";
        send(it_client->second.getFd(), msg3.c_str(), msg3.size(), 0);

        // msg4: ENDOFNAMES (366)
        std::string msg4 = ":ft_irc.1337 366 "
                        + it_client->second.getNickname()
                        + " " + channel
                        + " :End of /NAMES list\r\n";
        send(it_client->second.getFd(), msg4.c_str(), msg4.size(), 0);

        // broadcast JOIN to OTHER members (not joining client)
        std::map<int, Client*>& allMembers = channels[channel].getMembers();
        std::map<int, Client*>::iterator mit;
        for (mit = allMembers.begin(); mit != allMembers.end(); mit++)
        {
            if (mit->second->getFd() != it_client->second.getFd())
            {
                send(mit->second->getFd(), msg1.c_str(), msg1.size(), 0);
            }
        }
    }
    return 0;
}

std::vector<std::string> Join::spliter(std::string input)
{
    std::vector<std::string> result;

    size_t start = 0;
    size_t pos;

    while ((pos = input.find(',', start)) != std::string::npos)
    {
        result.push_back(input.substr(start, pos - start));
        start = pos + 1;
    }

    // add last part
    result.push_back(input.substr(start));

    return result;
}

void Join::broadcastToChannel(std::map<int, Client *> &members, std::string message)
{
    std::map<int, Client *>::iterator it;
    for (it = members.begin(); it != members.end(); it++)
    {
        if (send(it->second->getFd(),
                 message.c_str(),
                 message.size(),
                 0) == -1)
            throw std::runtime_error("send() failed");
    }
}
