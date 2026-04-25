#include "channel.hpp"
#include <sys/socket.h>

Channel::Channel() : userLimit(0), hasLimit(false), inviteOnly(false), hasKey(false), topicMode(true) {}
Channel::~Channel(){}
Channel::Channel(const std::string& name)
{
    this->name = name;
}
// std::string Channel::getModesString() {
//     #include <sstream>

//         std::string modes = "+";
//         if (this->inviteOnly) modes += "i";
//         if (this->topicMode)  modes += "t";
//         if (!this->key.empty()) modes += "k";
//         if (this->userLimit > 0) modes += "l";

//         if (!this->key.empty()) modes += " " + this->key;
//         if (this->userLimit > 0) {
//             std::stringstream ss;
//             ss << this->userLimit;
//             modes += " " + ss.str();
//         }
//     return modes;
// }
void Channel::setInviteOnly(bool status)
{
    this->inviteOnly = status;
}
std::string Channel::getModesString() {
    #include <sstream>

        std::string modes = "+";
        if (this->inviteOnly) modes += "i";
        if (this->topicMode)  modes += "t";
        if (!this->key.empty()) modes += "k";
        if (this->userLimit > 0) modes += "l";

        if (!this->key.empty()) modes += " " + this->key;
        if (this->userLimit > 0) {
            std::stringstream ss;
            ss << this->userLimit;
            modes += " " + ss.str();
        }
    return modes;
}
bool Channel::isInviteOnly() const
{
    return inviteOnly;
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
bool Channel::isInvited(Client* client)
{
    if (!client)
        return false;

    return invited.find(client->getFd()) != invited.end();
}
void Channel::setName(std::string name){
    this-> name = name;
}
void Channel::addInvite(Client* client)
{
    if (!client)
        return;
    invited[client->getFd()] = client;
}
std::map<int, Client*>& Channel::getInvited()
{
    return this->invited;
}
void Channel::removeInvite(Client* client)
{
    if (!client)
        return;
    invited.erase(client->getFd());
}
void Channel::setTopic(std::string topic){
    this-> topic = topic;
}
bool Channel::isKeyProtected() const
{
    return hasKey;
}
void Channel::removeKey(const std::string &key, int &flag)
{
    if (this->key == key)
    {
        this->key.clear();
        this->hasKey = false;
    }
    else
        flag = 1; // Key does not match, set flag to indicate error
}
void Channel::setKey(std::string key, int &flag)
{
    this-> key = key;
    this->hasKey = true;
    flag = 0; // Key set successfully, reset flag
}

void Channel::setFristKey(std::string key)
{
    this-> key = key;
}
void Channel::addUser(Client& client) {
    users.push_back(&client); // or your container logic
}
void Channel::setUserLimit(int limit, int* flag)
{
    if (limit < 0)
    {
        *flag = 1;
        return; // Invalid limit, you might want to handle this case
    }
    else if (limit > INT_MAX)
    {
        *flag = 1;
        return; // Limit exceeds maximum integer value, handle as needed
    }
    this-> userLimit = limit;
    this->hasLimit = true;
}

void Channel::addMember(Client* client)
{
    members[client->getFd()] = client;
}
std::map<int, Client*>& Channel::getMembers(){
    return this->members;
}

std::map<int, Client*>& Channel::getOperators(){
    return this->operators;
}
// members methods
// std::map<std::string, Client*>& Channel::getNick(){
//     return this->nick;
// }

void Channel::removeMember(Client* client){
    if (members.find(client->getFd()) != members.end())
    {
        this->members.erase(client->getFd());
    }
    if(operators.find(client->getFd()) != operators.end()){
        this->operators.erase(client->getFd());
    }
}
void Channel::removeLimit()
{
    this->userLimit = 0;
    this->hasLimit = false;
}
bool Channel::isMember(Client *client)
{
    if (!client)
        return false;
    if (members.find(client->getFd()) != members.end())
        return true;
    return false;
}
// void Channel::addOperatornick(Client* client){
//     this->nick[client->getNickname()] = client;
// }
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
        std::string msg = ":" + sender->second->getNickname() + "!"
            + sender->second->getUsername() + "@"
                + sender->second->getHostname() + " PRIVMSG "
                    + this->getName() + " :" + message + "\r\n";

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
bool Channel::getTopicMode() const{
    return this->topicMode;
}

void Channel::setTopicMode(bool mode){
    this->topicMode = mode;
}
