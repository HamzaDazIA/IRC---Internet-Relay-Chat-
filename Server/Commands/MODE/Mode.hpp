#ifndef MODE_HPP
#define MODE_HPP

#include <vector>
#include <string>
#include <map>
#include "../Command.hpp"
#include "../../errorServer.hpp" // Adjusted path to errors.hpp
#include "../../../Client/Client.hpp"

class Mode : public Command
{
protected:
    std::string upper;

public:
    Mode();
    ~Mode();
    bool isChannel(const std::string &target);
    int execute(std::vector<std::string> command, std::map<int, Client>::iterator &it_client);
    bool check_user_in_channel(Client *client, Channel &channel); // Added return type
};


#endif
