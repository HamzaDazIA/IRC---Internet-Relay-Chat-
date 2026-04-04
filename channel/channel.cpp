#include "channel.hpp"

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