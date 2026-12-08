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
    std::map<int, Client *> members;
    std::map<int, Client *> operators;
    std::map<int, Client *> invited;
    std::vector<Client *> users;

public:
    Channel();
    ~Channel();
    std::string getModesString();
    Channel(const std::string &name);
    std::string getName();
    void setInviteOnly(bool status);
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
    std::map<int, Client *> &getInvited();

    void setTopic(std::string topic);
    void setKey(std::string key, int &flag);
    void setUserLimit(int limit, int *flag);
    void removeLimit();
    void broadcast(std::string message);
    bool isInvited(Client *client);
    void setName(std::string name);
    void addInvite(Client *client);
    void removeInvite(Client *client);

    void addMember(Client *client);
    void removeMember(Client *client);
    bool isMember(Client *client);

    void addOperator(Client *client);
    void removeOperator(Client *client);
    bool isOperator(Client *client);
    void setFristKey(std::string key);
    void broadcastToChannel(std::string message , int fd);
    bool isMemberByFD(int fd);
};

#endif
