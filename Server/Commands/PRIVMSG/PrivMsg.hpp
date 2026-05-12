#ifndef PRIVMSG_HPP
#define PRIVMSG_HPP


#include "../../Server.hpp"
#include "../Command.hpp"
#include "../../../Client/Client.hpp"
 
class Privmsg : public  Command
{
    public:
        Privmsg();
        ~Privmsg();
        int execute(std::vector<std::string> commands, std::map<int, Client>::iterator &it_client);
        
};

#endif
