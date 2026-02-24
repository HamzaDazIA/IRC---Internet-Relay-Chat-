#ifndef JOIN
#define JOIN

#include "../Command.hpp"

class Join : public Command
{
    public :
        Join();
        ~Join();
        int  execute(std::vector<std::string> commandss , std::map<int, Client>::iterator &it_client);    
};

#endif;