#ifndef JOIN_HPP
#define JOIN_HPP

#include <vector>
#include <map>
#include <string>
#include "../Command.hpp"
#include "../../../Client/Client.hpp"

class Join : public Command
{
    public:
        Join();
        ~Join();
        int execute(std::vector<std::string> commands,
                    std::map<int, Client>::iterator &it_client);
    private:
        std::vector<std::string>spliter(std::string input);
        void broadcastToChannel(std::map<int, Client*>& members, std::string message);
};


#endif
