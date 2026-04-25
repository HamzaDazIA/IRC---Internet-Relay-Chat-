#ifndef CHANNEL_HPP
#define CHANNEL_HPP

#include <string>
#include <map>
#include "../Client/Client.hpp"
#include <vector>
#include <sstream>
#include <climits>

class Channel
{
private:
    std::string name;
    std::string topic;
    std::string key;
    int userLimit;
    bool hasLimit;
    bool inviteOnly;
    bool hasKey;
    bool topicMode;
    //std::map<std::string, Client *> nick; // Map of channel name to Channel object
    std::map<int, Client *> members;
    std::map<int, Client *> operators;
    std::map<int, Client *> invited;
    std::vector<Client *> users;

public:
    Channel();
    ~Channel();
    std::string getModesString();
    Channel(const std::string &name);
    // bool isKeyProtected() const;
    std::string getName();
    void setInviteOnly(bool status);
    // std::string getModesString();
    bool isInviteOnly() const;
    bool getTopicMode() const;
    void setTopicMode(bool mode);
    void removeKey(const std::string &key, int &flag);
    bool isKeyProtected() const;
    std::string getTopic();

    std::string getKey();
    void addUser(Client &client);
    int getUserLimit();
    std::map<int, Client *> &getMembers();
    std::map<int, Client *> &getOperators();
    //std::map<std::string, Client *> &getNick();
    std::map<int, Client *> &getInvited();

    // void setName(std::string name);
    void setTopic(std::string topic);
    void setKey(std::string key, int &flag);
    void setUserLimit(int limit, int *flag);
    void removeLimit();
    void broadcast(std::string message);
    bool isInvited(Client *client);
    void setName(std::string name);
    void addInvite(Client *client);
    void removeInvite(Client *client);

    // members methods
    void addMember(Client *client);
    void removeMember(Client *client);
    bool isMember(Client *client);

    // operators methods
    void addOperator(Client *client);
    //void addOperatornick(Client *client);
    void removeOperator(Client *client);
    bool isOperator(Client *client);
    void setFristKey(std::string key);
        //brodcat methods
    void broadcastToChannel(std::string message , int fd);
    bool isMemberByFD(int fd);
};

#endif
