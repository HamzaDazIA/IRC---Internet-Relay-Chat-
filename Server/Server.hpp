#ifndef Server_HPP
#define Server_HPP
#include  "../channel/channel.hpp"
#include <sys/socket.h>
#include <iostream>
#include <fcntl.h>
#include <map>
#include <vector>
#include <poll.h>
#include <netinet/in.h>
#include <unistd.h>
#include "../Client/Client.hpp"
#include "../helper_functions/help.hpp"
#include <sstream>
#include <set>
#include <cerrno>
#include <cstdlib>
#include <signal.h>
#include <arpa/inet.h>
#include "errorServer.hpp"


//=== ERROR CODES AND MESSAGES ===
// Return value indicating failure for system calls
#define FAILED -1


class Server
{
    private:
        int port ;
        std::string password;
        std::vector<struct pollfd> fds;
        std::map<int, Client> clients;
        std::string serverNAME;
        std::string serverVERSION;
        std::map<std::string, Client *> nick_names;
        std::map<std::string, Channel> channels;

    public:
        Server();
        Server(int port, std::string password);
        ~Server();
        int get_port(void) const ;
        void run(void);
        std::string get_password(void) const;
        int start_server(void);
        void removeNickMap(std::string nick);
        // set Containers
        Client* getClientByNick(const std::string& nick);
        void check_nickname(std::string nickname, std::string old);
        void set_NickNames(std::string Nick, std::map<int, Client>::iterator &client);
        void fd_to_NonBlocking(int &fd);

        //handel clients
            void handelNewClient(int &server_fd);
            void handelClient(struct pollfd &even_client);
            void handelBuffer(std::map<int, Client>::iterator &it);
            void handelCommand(std::map<int, Client>::iterator &it_client , std::string commad);

        // Send welcome messages (001-004) to successfully registered client
            void wellcomeMSG(std::map<int, Client>::iterator &it_client);
            std::map<std::string, Channel>& singleChannel(const std::string& channelName);
            //channel
            std::map<std::string, Channel>& getChannels();
            
};

#endif
