#include "Nick.hpp"
#include "../../Server.hpp"
#include "../../../helper_functions/help.hpp"
#include <iostream>

Nick::Nick() : Command()
{
    this->upper = "NICK";
    this->lower = "nick";
}

Nick::~Nick() {}

bool Nick::parsingNICK(std::string &nick)
{

    if (nick.empty())
        return false;

    if (isdigit(nick[0]))
        return false;
    std::string allowed = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789[]\\`_^{|}-";


    for (size_t i = 0; i < nick.size(); i++)
    {
        if (allowed.find(nick[i]) == std::string::npos)
        {
            return false;
        }
    }

    return true;
}


int Nick::execute(std::vector<std::string> commandss, std::map<int, Client>::iterator &it_client)
{
    if (commandss[0] == this->upper || commandss[0] == this->lower) 
    {
        if (it_client->second.isAuthenticated() == true)
        {
            if (commandss.size() < 2)
            {
                std::string nick = Help::nick_name(it_client->second.getNickname());
                std::string err = ERR_NONICKNAMEGIVEN(nick);
                if (send(it_client->first, err.c_str(), err.length(), 0) < 0)
                {
                    throw std::runtime_error("Error sending ERR_NONICKNAMEGIVEN to client.");
                }
                return 0;
            }
            else
            {
                bool status = this->parsingNICK(commandss[1]);
                if (status == false)
                {
                    std::string clientNick = Help::nick_name(it_client->second.getNickname());
                    std::string err = ERR_ERRONEUSNICKNAME(clientNick, commandss[1]);
                    if (send(it_client->first, err.c_str(), err.length(), 0) < 0)
                    {
                        throw std::runtime_error("Error sending ERR_ERRONEUSNICKNAME to client.");
                    }
                    return 0;
                }
                else
                {  
                    try
                    {
                        std::string oldNickname = it_client->second.getNickname();
                        server->check_nickname(commandss[1], oldNickname , it_client->first);
                        it_client->second.setNickname(commandss[1]);
                        server->set_NickNames(commandss[1], it_client);
                        if (it_client->second.getNickname() != "" && it_client->second.getUsername() != "")
                        {
                            if (it_client->second.isRegistered() == false)
                            {
                                it_client->second.setRegistered(true);
                                server->wellcomeMSG(it_client);
                            }
                        }

                    }
                    catch (int e)
                    {
                        if (e == 433)
                        {
                            std::string clientNick = Help::nick_name(it_client->second.getNickname());
                            std::string err = ERR_NICKNAMEINUSE(clientNick, commandss[1]);
                            if (send(it_client->first, err.c_str(), err.length(), 0) < 0)
                            {
                                throw std::runtime_error("Error sending ERR_NICKNAMEINUSE to client.");
                            }
                            return 0;
                        }
                    }
                }
            }
        }
        else
        {
            std::string nick = Help::nick_name(it_client->second.getNickname());
            std::string err = ERR_NOTREGISTERED(nick);
            if (send(it_client->first, err.c_str(), err.length(), 0) < 0)
            {
                throw std::runtime_error("Error sending ERR_NOTREGISTERED to client.");
            }
            return 0;
        }
            
    }
    else
    { 
        return (1);
    }
    return (0);
}