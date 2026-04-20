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
    if (command.empty() || (command[0] != "MODE" && command[0] != "mode"))
        return -1;
    // std::cout << "command[0]: " << command[0] << std::endl;
    if (command[0] == "MODE" || command[0] == "mode")
    {
        if (command.size() < 2)
        {
            std::string err = ERR_NEEDMOREPARAMS(it_client->second.getNickname(), "MODE");
            send(it_client->first, err.c_str(), err.length(), 0);
            return 0;
        }
        if (!command[1].empty() && command[1][0] == '#') // مشي command[1] == "#"
        {
            // handle channel mode
            std::string channelName = command[1];
            std::map<std::string, Channel> &channels = this->server->getChannels();
            //  std::cout << "Checking if channel " << channelName << " exists for MODE command." << std::endl;
            if (channels.find(channelName) == channels.end())
            {
                std::string err = ERR_NOSUCHCHANNEL(it_client->second.getNickname(), channelName);
                send(it_client->first, err.c_str(), err.length(), 0);
                return 0;
            }
            else
            {
                // Channel exists, handle mode changes
                // Example: Change the mode of the channel
                if (command.size() < 3)
                {
                    std::string err = ERR_NEEDMOREPARAMS(it_client->second.getNickname(), "MODE " + channelName);
                    send(it_client->first, err.c_str(), err.length(), 0);
                    return 0;
                }
            }
            std::string modeChange = command[2];
            Channel &channel = channels[channelName];
            // std::map<std::string, Channel>& chnls = this->server->singleChannel(channelName);

            // size_t argIndex = 3; // arguments كيبداو من هنا
            // char sign = 0;

            // 🔒 permission check خارج loop
            if (!channel.isOperator(&it_client->second))
            {
                std::string err = ERROR_NOPRIVILEGES(
                    it_client->second.getNickname(), channelName);
                send(it_client->first, err.c_str(), err.length(), 0);
                return 0;
            }
            std::string modeStr = command[2];

            // size_t argIndex = 3;
            // char sign = 0;
            // int l = 0;
            // for (size_t i = 0; i < command[2].size(); i++)
            // {
            //     std::cout << "afadfdfdfdfdfdsfd" << std::endl;
            //     l = 1;
            //     char c = command[2][i];

            //     if (c == '+' || c == '-')
            //     {
            //         sign = c;
            //         continue;
            //     }

            //     if (sign != '+' && sign != '-')
            //     {
            //         // treat as implicit '+'
            //         sign = '+';
            //     }

            //     std::string modeChange;
            //     modeChange += sign;
            //     modeChange += c;

            //     std::string arg = "";
            //     std::cout << "Processing mode change: " << modeChange << std::endl;

            //     // if (c == 'o' || c == 'k' || c == 'l')
            //     // {
            //     //     if (argIndex >= command.size())
            //     //     {
            //     //         std::string err = ERR_CHANOPRIVSNEEDED(
            //     //             it_client->second.getNickname(), "MODE");
            //     //         send(it_client->first, err.c_str(), err.length(), 0);
            //     //         return 0;
            //     //     }
            //     //     arg = command[argIndex++];
            //     // }

            //     std::cout << "[MODE] " << modeChange << " arg=" << arg << std::endl;

            //     // ---- APPLY ----
            //     std::cout << "Applying mode change: " << modeChange << " with arg: " << arg << std::endl;
            //     if (modeChange == "+o" || modeChange == "-o")
            //     {
            //         if (arg.empty() || arg[0] == '#')
            //         {
            //             std::string err = ERR_NOSUCHNICK(
            //                 it_client->second.getNickname(), arg);
            //             send(it_client->first, err.c_str(), err.length(), 0);
            //             return 0;
            //         }

            //         Client* target = server->getClientByNick(arg);
            //         if (!target)
            //         {
            //             std::string err = ERR_NOSUCHNICK(
            //                 it_client->second.getNickname(), arg);
            //             send(it_client->first, err.c_str(), err.length(), 0);
            //             return 0;
            //         }

            //         if (modeChange == "+o")
            //             channel.addOperator(target);
            //         else
            //             channel.removeOperator(target);
            //     }
            //     else if (modeChange == "+i")
            //         channel.setInviteOnly(true);
            //     else if (modeChange == "-i")
            //         channel.setInviteOnly(false);
            //     else if (modeChange == "+k")
            //         channel.setKey(arg);
            //     else if (modeChange == "-k")
            //         channel.removeKey();
            //     else if (modeChange == "+l")
            //         channel.setUserLimit(std::atoi(arg.c_str()));
            //     else if (modeChange == "-l")
            //         channel.removeLimit();
            //     else
            //     {
            //         std::cout << "Unknown mode: " << c << std::endl;

            //         std::string err = ERR_UNKNOWNMODE(
            //             it_client->second.getNickname(),
            //             std::string(1, c), // مهم: غير char
            //             channelName,
            //             "channel");

            //         send(it_client->first, err.c_str(), err.length(), 0);

            //         continue; // 🔥 ما توقفش loop
            //     }
            // }
            // char sign = 0;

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

                // ✅ غير هادو لي كيحتاجو arg
                if (c == 'o' || c == 'k' || c == 'l')
                {
                    if (argIndex >= command.size())
                    {
                        std::string err = ERR_NEEDMOREPARAMS(
                            it_client->second.getNickname(), "MODE");
                        send(it_client->first, err.c_str(), err.length(), 0);
                        return 0;
                    }
                    arg = command[argIndex++];
                }

                std::cout << "[MODE] " << modeChange << " arg=" << arg << std::endl;

                // ---- APPLY ----
                if (c == 'o')
                {
                    Client *target = server->getClientByNick(arg);
                    if (!target)
                    {
                        std::string err = ERR_NOSUCHNICK(
                            it_client->second.getNickname(), arg);
                        send(it_client->first, err.c_str(), err.length(), 0);
                        continue;
                    }
                    if (!channel.isMember(target))
                    {
                        std::string err = ERROR_USERNOTINCHANNEL(
                            it_client->second.getNickname(),
                            target->getNickname(),
                            channelName);

                        send(it_client->first, err.c_str(), err.length(), 0);
                        continue;
                    }
                    if (sign == '+')
                    {
                        if (check_user_in_channel(target, channel) == false)
                        {
                            std::string err = ERROR_USERNOTINCHANNEL(
                                it_client->second.getNickname(), arg, channelName);
                            send(it_client->first, err.c_str(), err.length(), 0);
                            continue;
                        }
                        channel.addOperator(target);
                    }
                    else
                        channel.removeOperator(target);
                }
                else if (c == 't')
                {
                    if (sign == '+')
                        channel.setTopicMode(true);
                    else
                        channel.setTopicMode(false);
                }
                else if (c == 'i')
                {
                    channel.setInviteOnly(sign == '+');
                }
                else if (c == 'k')
                {
                    if (sign == '+')
                        channel.setKey(arg);
                    else
                        channel.removeKey();
                }
                else if (c == 'l')
                {
                    if (sign == '+')
                        channel.setUserLimit(std::atoi(arg.c_str()));
                    else
                        channel.removeLimit();
                }
                else
                {
                    std::string err = ERR_UNKNOWNMODE(
                        it_client->second.getNickname(),
                        std::string(1, c));

                    send(it_client->first, err.c_str(), err.length(), 0);
                    continue;
                }
            }
            // Notify the channel about the mode change
            std::string fullModes = command[2];
            std::string response = ":" + it_client->second.getNickname() +
                                   " MODE " + channelName + " " + fullModes + "\r\n";
            channel.broadcast(response);
            // For example, you can check the mode flags and parameters and update the channel's mode accordingly
            // Then send appropriate responses back to the client
            // return 0;
        }
        else
        {
            // handle user mode
        }
        // return 0;
        // Handle MODE command logic here
        // For example, you can check the target (channel or user) and the mode changes
        // Then send appropriate responses back to the client
        // return 0;
    }
    return 0; // Command not handled by this class
}
