#ifndef CHANNEL_HPP
#define CHANNEL_HPP

#include <string>
#include <map>
#include "../Client/Client.hpp"

class Channel
{
    private:
        std::string name;
        std::string topic;
        std::string key;
        int userLimit;
        std::map<int, Client*> members;
        std::map<int, Client*> operators;
    public:
        Channel();
        ~Channel();

        std::string getName();
        std::string getTopic();
        std::string getKey();
        int getUserLimit();
        std::map<int, Client*>& getMembers();
        std::map<int, Client*>& getOperators();

        void setName(std::string name);
        void setTopic(std::string topic);
        void setKey(std::string key);
        void setUserLimit(int limit);

        // members methods
        void addMember(Client* client);
        void removeMember(Client* client);
        bool isMember(Client* client);
        bool isMemberByFD(int fd);

        // operators methods
        void addOperator(Client* client);
        void removeOperator(Client* client);
        bool isOperator(Client* client);

        //brodcat methods
        void broadcastToChannel(std::string message , int fd);
};

#endif