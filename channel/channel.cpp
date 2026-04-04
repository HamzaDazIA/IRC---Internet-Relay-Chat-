#include "channel.hpp"
#include <sys/socket.h>

Channel::Channel() : inviteOnly(false) {}

Channel::~Channel(){}
Channel::Channel(const std::string& name)
{
    this->name = name;
}
void Channel::setInviteOnly(bool status)
{
    this->inviteOnly = status;
}

bool Channel::isInviteOnly() const
{
    return this->inviteOnly;
}
std::string Channel::getName()
{
    return this->name;
}
void Channel::broadcast(std::string message)
{
    for (std::map<int, Client*>::iterator it = members.begin(); it != members.end(); ++it)
    {
        send(it->first, message.c_str(), message.length(), 0);
    }
}
std::string Channel::getTopic(){
    return this->topic;
}

std::string Channel::getKey(){
    return this->key;
}

int Channel::getUserLimit(){
    return this->userLimit;
}

void Channel::setName(std::string name){
    this-> name = name;
}

void Channel::setTopic(std::string topic){
    this-> topic = topic;
}
bool Channel::isKeyProtected() const
{
    return hasKey;
}
void Channel::removeKey()
{
    this->key.clear();
    this->hasKey = false;
}
void Channel::setKey(std::string key){
    this-> key = key;
    this->hasKey = true;
}

void Channel::setUserLimit(int limit){
    this-> userLimit = limit;
    this->hasLimit = true;
}

std::map<int, Client*>& Channel::getMembers(){
    return this->members;
}

std::map<int, Client*>& Channel::getOperators(){
    return this->operators;
}
// members methods
std::map<std::string, Client*>& Channel::getNick(){
    return this->nick;
}

void Channel::removeMember(Client* client){
    if (members.find(client->getFd()) != members.end())
    {
        this->members.erase(client->getFd());
    }
}
void Channel::removeLimit()
{
    this->userLimit = 0;
    this->hasLimit = false;
}
bool Channel::isMember(Client* client)
{
    std::map<int, Client*>::iterator it = members.begin();

    std::cout << "it->second->getNickname(): " << it->second->getNickname() << std::endl;
    std::cout << "client->getNickname(): " << client->getNickname() << std::endl;
    while (it != members.end())
    {
        if (it->second->getNickname() == client->getNickname())
            return true;
        ++it;
    }
    return false;
}
void Channel::addOperatornick(Client* client){
    this->nick[client->getNickname()] = client;
}
// operators methods
void Channel::addOperator(Client* client){
    this->operators[client->getFd()] = client;
}

void Channel::removeOperator(Client* client){
    if (operators.find(client->getFd()) != operators.end())
    {
        this->operators.erase(client->getFd());
    }
}

bool Channel::isOperator(Client* client){
    if (operators.find(client->getFd()) != operators.end())
        return true;
    return false;
}
