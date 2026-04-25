#include "Mode.hpp"
#include "../../Server.hpp"
#include "../../../channel/channel.hpp"

Mode::Mode() {}
Mode::~Mode() {}

bool Mode::isChannel(const std::string &target)
{
    return (!target.empty() && target[0] == '#');
}
bool Mode::check_user_in_channel(Client *client, Channel &channel)
{
    return channel.isMember(client);
}
int Mode::execute(std::vector<std::string> command, std::map<int, Client>::iterator &it_client)
{
    int flag = 0;
    if (command.empty() || (command[0] != "MODE" && command[0] != "mode"))
        return -1;
    if (command[0] == "MODE" || command[0] == "mode")
    {
        if (command.size() < 2)
        {
            std::string err = ERR_NEEDMOREPARAMS(it_client->second.getNickname(), "MODE");
            if (send(it_client->first, err.c_str(), err.length(), 0) < 0)
                throw std::runtime_error("Error sending ERR_NEEDMOREPARAMS to client.");
            return 0;
        }
        if (!command[1].empty() && command[1][0] == '#') // مشي command[1] == "#"
        {
            // handle channel mode
            std::string channelName = command[1];
            std::map<std::string, Channel> &channels = this->server->getChannels();
            if (channels.find(channelName) == channels.end())
            {
                std::string err = ERR_NOSUCHCHANNEL(it_client->second.getNickname(), channelName);
                if (send(it_client->first, err.c_str(), err.length(), 0) < 0)
                    throw std::runtime_error("Error sending ERR_NOSUCHCHANNEL to client.");
                return 0;
            }
            else
            {
                std::string serverName = this->server->getServerName(); // Assuming a method to get server name
                Channel channel = channels[channelName];
                if (command.size() < 3)
                {
                    std::string modes = channel.getModesString();
                    std::string response = ":" + serverName + " 324 " + it_client->second.getNickname() +
                                        " " + channelName + " " + modes + "\r\n";
                    if (send(it_client->first, response.c_str(), response.length(), 0) < 0)
                        throw std::runtime_error("Error sending channel modes to client.");

                    return 0;
                }
                if (!channel.isOperator(&it_client->second)) {
                std::string err = ERR_CHANOPRIVSNEEDED(it_client->second.getNickname(), channelName);
                if (send(it_client->first, err.c_str(), err.length(), 0) < 0)
                    throw std::runtime_error("Error sending ERR_CHANOPRIVSNEEDED to client.");
                return 0;
            }
            }
            std::string modeChange = command[2];
            Channel &channel = channels[channelName];

            if (!channel.isOperator(&it_client->second))
            {
                std::string err = ERROR_NOPRIVILEGES(
                    it_client->second.getNickname(), channelName);
                if (send(it_client->first, err.c_str(), err.length(), 0) < 0)
                    throw std::runtime_error("Error sending ERR_CHANOPRIVSNEEDED to client.");
                return 0;
            }
            std::string modeStr = command[2];
            size_t argIndex = 3;
            char sign = 0;

            for (size_t i = 0; i < command[2].size(); i++)
            {
                char c = command[2][i];

                if (c == '+' || c == '-')
                {
                    sign = c;
                    continue;
                }

                if (sign != '+' && sign != '-')
                    sign = '+';

                std::string modeChange;
                modeChange += sign;
                modeChange += c;
                std::string arg = "";
                if (c == 'o' || c == 'k' || c == 'l') {
                    if (argIndex >= command.size()) {
                        // بدلاً من return 0، نرسل ردوداً محددة لكل حالة ونكمل الـ loop
                        if (c == 'o') {
                            std::string err = ":" + server->getServerName() + " 696 " + it_client->second.getNickname() +
                                            " " + channelName + " k * :You must specify a parameter for the key mode. Syntax: <key>.\r\n";
                            if (send(it_client->first, err.c_str(), err.length(), 0) < 0)
                                throw std::runtime_error("Error sending ERR_INVALIDMODEPARAM to client.");
                            flag = 1;
                        } else if (c == 'k') {
                            // RPL_INVALIDMODEPARAM (696) لنقص كلمة السر
                            std::string err = ":" + server->getServerName() + " 696 " + it_client->second.getNickname() +
                                            " " + channelName + " k * :You must specify a parameter for the key mode. Syntax: <key>.\r\n";
                            if (send(it_client->first, err.c_str(), err.length(), 0) < 0)
                                throw std::runtime_error("Error sending ERR_INVALIDMODEPARAM to client.");
                            flag = 1;
                        } else if (c == 'l') {
                            // RPL_INVALIDMODEPARAM (696) لنقص الحد الأقصى للمستخدمين
                            std::string err = ":" + server->getServerName() + " 696 " + it_client->second.getNickname() +
                                            " " + channelName + " l * :You must specify a parameter for the limit mode. Syntax: <limit>.\r\n";
                            if (send(it_client->first, err.c_str(), err.length(), 0) < 0)
                                throw std::runtime_error("Error sending ERR_INVALIDMODEPARAM to client.");
                            flag = 1;
                        }
                        continue; // 🔥 مهم جداً: استمر لمعالجة الأنماط التالية ولا تخرج من الدالة
                    }
                    arg = command[argIndex++];
                }


                // ---- APPLY ----
                if (c == 'o')
                {
                    flag = 0; // Reset flag for each mode change
                    Client *target = server->getClientByNick(arg);
                    if (!target)
                    {
                        std::string err = ERR_NOSUCHNICK(
                            it_client->second.getNickname(), arg);
                        if (send(it_client->first, err.c_str(), err.length(), 0) < 0)
                            throw std::runtime_error("Error sending ERR_NOSUCHNICK to client.");
                        flag = 1;
                        continue;
                    }
                    if (!channel.isMember(target)) {
                            // ERR_USERNOTINCHANNEL (441)
                            std::string err = ":" + server->getServerName() + " 441 " + it_client->second.getNickname() +
                                            " " + arg + " " + channelName + " :They aren't on that channel\r\n";
                            if ( send(it_client->first, err.c_str(), err.length(), 0) < 0)
                                throw std::runtime_error("Error sending ERR_USERNOTINCHANNEL to client.");
                             flag = 1;
                            continue; // توقف هنا ولا تجعله operator
                        }
                    else if (sign == '+')
                    {
                        flag = 0; // Reset flag for successful operation
                        if (check_user_in_channel(target, channel) == false)
                        {
                            std::string err = ERROR_USERNOTINCHANNEL(
                                it_client->second.getNickname(), arg, channelName);
                            if ( send(it_client->first, err.c_str(), err.length(), 0) < 0)
                                throw std::runtime_error("Error sending ERR_USERNOTINCHANNEL to client.");
                             flag = 1;
                            continue;
                        }
                        channel.addOperator(target);
                                    char fullModes = c;
                        std::string response = ":" + it_client->second.getNickname() +
                                            " MODE " + channelName + " " + fullModes + "\r\n";
                        channel.broadcast(response);
                    }
                    else
                    {
                        flag = 0; // Reset flag for successful operation
                         if (check_user_in_channel(target, channel) == false)
                        {
                            std::string err = ERROR_USERNOTINCHANNEL(
                                it_client->second.getNickname(), arg, channelName);
                            if ( send(it_client->first, err.c_str(), err.length(), 0) < 0)
                                throw std::runtime_error("Error sending ERR_USERNOTINCHANNEL to client.");
                             flag = 1;
                            continue;
                        }
                        channel.removeOperator(target);
                                    char fullModes = c;
                        std::string response = ":" + it_client->second.getNickname() +
                                            " MODE " + channelName + " " + fullModes + "\r\n";
                        channel.broadcast(response);
                    }
                }
                else if (c == 't')
                {
                    flag = 0; // Reset flag for each mode change
                    if (sign == '+')
                        channel.setTopicMode(true);
                    else
                        channel.setTopicMode(false);
                                    char fullModes = c;
                        std::string response = ":" + it_client->second.getNickname() +
                                            " MODE " + channelName + " " + fullModes + "\r\n";
                        channel.broadcast(response);
                }
                else if (c == 'i')
                {
                    flag = 0; // Reset flag for each mode change
                    channel.setInviteOnly(sign == '+');
                                    char fullModes = c;
                        std::string response = ":" + it_client->second.getNickname() +
                                            " MODE " + channelName + " " + fullModes + "\r\n";
                        channel.broadcast(response);
                }
                else if (c == 'k')
                {
                    flag = 0; // Reset flag for each mode change
                    if (sign == '+')
                        channel.setKey(arg, flag);
                    else
                    {
                        if (arg == channel.getKey())
                            channel.removeKey(arg, flag);
                        else
                        {
                            std::string err = ERR_KEYSET(
                                it_client->second.getNickname(), channelName);

                            if (send(it_client->first, err.c_str(), err.length(), 0) < 0)
                                throw std::runtime_error("Error sending ERR_KEYSET to client.");
                             flag = 1;
                            continue;
                        }
                    }
                    if (flag == 0)
                    {
                                    char fullModes = c;
                        std::string response = ":" + it_client->second.getNickname() +
                                            " MODE " + channelName + " " + fullModes + "\r\n";
                        channel.broadcast(response);
                    }
                    else
                    {
                        std::string err = ERR_KEYSET(
                            it_client->second.getNickname(), channelName);

                        if (send(it_client->first, err.c_str(), err.length(), 0) < 0)
                            throw std::runtime_error("Error sending ERR_KEYSET to client.");
                        continue;
                    }
                }
                else if (c == 'l')
                {
                    flag = 0; // Reset flag for each mode change
                    if (sign == '+')
                        channel.setUserLimit(std::atoi(arg.c_str()), &flag);
                    else
                        channel.removeLimit();
                                    char fullModes = c;
                        std::string response = ":" + it_client->second.getNickname() +
                                            " MODE " + channelName + " " + fullModes + "\r\n";
                        channel.broadcast(response);
                }
                else
                {
                    std::string err = ERR_UNKNOWNMODE(
                        it_client->second.getNickname(),
                        std::string(1, c));

                    if (send(it_client->first, err.c_str(), err.length(), 0) < 0)
                        throw std::runtime_error("Error sending ERR_UNKNOWNMODE to client.");
                     flag = 1;
                    continue;
                }
            }
            // Notify the channel about the mode change
            // if (flag == 0)
            // {
            // char fullModes = c;
            // std::string response = ":" + it_client->second.getNickname() +
            //                        " MODE " + channelName + " " + fullModes + "\r\n";
            // channel.broadcast(response);
            // }
            // For example, you can check the mode flags and parameters and update the channel's mode accordingly
            // Then send appropriate responses back to the client
            // return 0;
        }
        else
        {
            // handle user mode
            // if (sign == '+')
            //     target->setUserMode(true); // Example: setting user mode to true
            // else
            //     target->setUserMode(false); // Example: removing user mode
        }
        // return 0;
        // Handle MODE command logic here
        // For example, you can check the target (channel or user) and the mode changes
        // Then send appropriate responses back to the client
        // return 0;
    }
    return 0; // Command not handled by this class
}
