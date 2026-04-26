#ifndef BOT_HPP
#define BOT_HPP

#define ENDL "\r\n"

#include "../helper_functions/help.hpp"
#include <cstring>


#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <signal.h>
#include <arpa/inet.h>
class Bot 
{
    private:
        int fd;
        std::vector<std::string> movies;
        std::vector<std::string> games;
        std::vector<std::string> musics;
    public:
        Bot();
        ~Bot();
        void setFdBot(int fd);
        int getFdBot() const;
        void Run(char *serverAddress, short port, std::string password);
        void setAutotication(std::string password);
        static void signalHandler(int sig);
        void handelServerMessage(std::string message);
        void options(std::string msg, std::string sender);
        void prepareMOVIE();
        void prepareGAME();
        void prepareMUSICS();
};
#endif