#ifndef Server_HPP
#define Server_HPP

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
        std::set<std::string> nicknames;
        std::string serverNAME;
        std::string serverVERSION;
    public :
        Server();
        Server(int port, std::string password);
        ~Server();
        int get_port(void) const ;
        std::string  get_password(void) const;
        void start_server(void);

        //set Containers
            void set_newNICKNAMEs(std::string nickname , std::string old);

            void fd_to_NonBlocking(int &fd);

        //handel clients
            void handelNewClient(int &server_fd);
            void handelClient(struct pollfd &even_client);
            void handelBuffer(std::map<int, Client>::iterator &it);
            void handelCommand(std::map<int, Client>::iterator &it_client , std::string commad);

        // Send welcome messages (001-004) to successfully registered client
            void wellcomeMSG(std::map<int, Client>::iterator &it_client);
};

#endif