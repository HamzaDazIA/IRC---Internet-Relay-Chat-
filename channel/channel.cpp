#include "channel.hpp"
#include <sys/socket.h>

Channel::Channel(){}

Channel::~Channel(){}

std::string Channel::getName()
{
    return this->name;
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

void Channel::setKey(std::string key){
    this-> key = key;
}

void Channel::setUserLimit(int limit){
    this-> userLimit = limit;
}

std::map<int, Client*>& Channel::getMembers(){
    return this->members;
}

std::map<int, Client*>& Channel::getOperators(){
    return this->operators;
}
// members methods
void Channel::addMember(Client* client)
{
    this->members[client->getFd()] = client;
}

void Channel::removeMember(Client* client){
    if (members.find(client->getFd()) != members.end())
    {
        this->members.erase(client->getFd());
    }
}

bool Channel::isMember(Client* client){
    if (members.find(client->getFd()) != members.end())
        return true;
    return false;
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

void Channel::broadcastToChannel(std::string message , int fd)
{
    std::map<int, Client *>::iterator sender = this->members.find(fd);
    for (std::map<int, Client *>::iterator it = this->members.begin(); it != this->members.end(); it++)
    {
        if (it->second->getFd() == fd)
            continue;
        std::string msg = sender->second->getNickname() + "!" 
            + sender->second->getUsername() + "@" 
                + sender->second->getHostname() + " PRIVMSG " 
                    + this->getName() + message + "\r\n";

        if (send(it->second->getFd(), msg.c_str(), msg.size(), 0) < 0)
            throw std::runtime_error("send() failed");
    }
}

bool Channel::isMemberByFD(int fd)
{
    if (this->members.find(fd) == this->members.end())
        return false;
    return true;
}
