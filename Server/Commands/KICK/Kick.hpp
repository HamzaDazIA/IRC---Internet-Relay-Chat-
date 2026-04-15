#ifndef KICK_HPP
#define KICK_HPP

#include <vector>
#include <map>
#include <string>
#include "../Command.hpp"
#include "../../../Client/Client.hpp"

class Kick : public Command
{
    public:
        Kick();
        ~Kick();
        int execute(std::vector<std::string> commands,
                    std::map<int, Client>::iterator &it_client);
    private:
        std::vector<std::string>spliter(std::string input);
        void broadcastToChannel(std::map<int, Client*>& members, std::string message);
};

#endif
