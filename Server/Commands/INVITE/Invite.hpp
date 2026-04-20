#ifndef INVITE_HPP
#define INVITE_HPP

#include <vector>
#include <string>
#include <map>
#include "../Command.hpp"
#include "../../errorServer.hpp" // Adjusted path to errors.hpp
#include "../../../Client/Client.hpp"

class Invite : public Command
{
// private:
//     Server *server;

public:
    Invite();
    ~Invite();

    int execute(std::vector<std::string> cmd,
                std::map<int, Client>::iterator &it_client);
};

#endif
