#include "PrivMsg.hpp"

Privmsg::Privmsg()
{
    this->upper = "PRIVMSG";
    this->lower = "privmsg";
}

Privmsg::~Privmsg() {}

int Privmsg::execute(std::vector<std::string> commands, std::map<int, Client>::iterator &it_client)
{

    
    if (commands[0] == this->lower || commands[0] == this->upper)
    {
        std::string nick = Help::nick_name(it_client->second.getNickname());
        if(commands.size() < 2)
        {
            std::string err = ERR_NORECIPIENT(nick, commands[0]);
            if (send(it_client->first, err.c_str(), err.length(), 0) < 0)
            {
                throw std::runtime_error("Error sending ERR_NOTEXTTOSEND to client.");
            }
            return 0;
        }

        

        int idx_message = Help::find_towpoints(commands);
        if (idx_message == 1)
        {
            std::string err = ERR_NORECIPIENT(nick, commands[0]);
            if (send(it_client->first, err.c_str(), err.length(), 0) < 0)
            {
                throw std::runtime_error("Error sending ERR_NOTEXTTOSEND to client.");
            }
            return 0;
        }
        if (idx_message == -1 && commands.size() == 2)
        {  
            std::string err = ERR_NOTEXTTOSEND(nick);

            if (send(it_client->first, err.c_str(), err.length(), 0) < 0)
            {
                throw std::runtime_error("Error sending ERR_NOTEXTTOSEND to client.");
            }
            return 0;
        }

        std::vector<std::string> targets = Help::split_target(commands[1]);
        if (targets.size() > 9)
        {
            std::string err = ERR_TOOMANYTARGETS(nick, commands[1]);
            if (send(it_client->first, err.c_str(), err.length(), 0) < 0)
                throw std::runtime_error("Error sending ERR_NOTEXTTOSEND to client.");
            return 0;
        }

        if (commands.size() > 2)
            commands[2] = Help::removetowpoints(commands[2]);
        else
            commands.push_back("");

        /* code */
        for (size_t i = 0; i < targets.size(); i++)
        {
                try
                {
                    if (!targets[i].empty() && targets[i][0] == '#')
                    {
                        std::map<std::string, Channel>::iterator it_chammel = this->server->findChannel(targets[i], it_client->second.getNickname(), it_client->first);
                        
                        if (commands[2][0] == '\0')
                        {
                            std::string err = ERR_NOTEXTTOSEND(nick);
                            if (send(it_client->first, err.c_str(), err.length(), 0) < 0)
                            {
                                throw std::runtime_error("Error sending ERR_NOTEXTTOSEND to client.");
                            }
                            return 0;
                        }
                        it_chammel->second.broadcastToChannel(commands[2], it_client->first);
                    }
                    else
                    {
                        std::map<std::string, Client *>::iterator it_recaiver = this->server->findClient(targets[i], it_client->first, it_client->second.getNickname().c_str());
                        std::string msg = ":" + it_client->second.getNickname() + "!" + it_client->second.getUsername() + "@" + it_client->second.getHostname() + " PRIVMSG " + targets[i] + " :" + commands[2] + ENDL;
                        if (send(it_recaiver->second->getFd(), msg.c_str(), msg.length(), 0) < 0)
                        {
                            throw std::runtime_error("send privMsg to client recaiver.");
                        }
                    }


                    std::cout << "Client " << it_client->first << " sent PRIVMSG to " << targets[i] << " " << commands[2] << std::endl;
                }
                catch(const std::exception& e)
                {
                    std::cerr << e.what() << '\n';
                    continue;
                }
        }
        
    }
    else
        return -1;
    return 0;
}
