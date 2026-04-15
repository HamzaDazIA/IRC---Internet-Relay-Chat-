#ifndef ERRORSERVER_HPP
#define ERRORSERVER_HPP

#define ENDL "\r\n"
// IRC Protocol Error Messages (RFC 1459)
// 464 ERR_PASSWDMISMATCH - Returned when password authentication fails
#define ERR_PASSWDMISMATCH(client) (":ft_irc.1337 464 " + (client) + " :Password incorrect." + ENDL)

// 421 ERR_UNKNOWNCOMMAND - Returned when client sends unrecognized command
#define ERR_UNKNOWNCOMMAND(client, command) (":ft_irc.1337 421 " + (client) + " " + (command) + " :Unknown command." + ENDL)
// 461 ERR_NEEDMOREPARAMS - Returned when command doesn't have enough parameters
#define ERR_NEEDMOREPARAMS(nick, comand) (":ft_irc.1337 461 " + nick + " " + comand + " :Not enough parameters." + ENDL)

// 462 ERR_ALREADYREGISTERED - Returned when client tries to re-register (PASS after authenticated)
#define ERR_ALREADYREGISTERED(nick) (":ft_irc.1337 462 " + nick + " :You may not reregister." + ENDL)

// 433 ERR_NICKNAMEINUSE - Returned when nickname is already taken by another client
#define ERR_NICKNAMEINUSE(nick) (":ft_irc.1337 433 " + nick + " " + nick + " :Nickname is already in use." + ENDL)

// 431 ERR_NONICKNAMEGIVEN - Returned when NICK command is sent without a nickname parameter
#define ERR_NONICKNAMEGIVEN(nick) (":ft_irc.1337 431 " + nick + " :No nickname given." + ENDL)

// 432 ERR_ERRONEUSNICKNAME - Returned when nickname contains invalid characters or format
#define ERR_ERRONEUSNICKNAME(nick) (":ft_irc.1337 432 " + nick + " :Erroneus nickname." + ENDL)

// 451 ERR_NOTREGISTERED - Returned when client tries to execute a command that requires registration before completing registration
#define ERR_NOTREGISTERED(nick, command) (":ft_irc.1337 451 " + nick + " " + command + " :You have not registered." + ENDL)

// 443 ERR_USERONCHANNEL - client already in channel
#define ERR_USERONCHANNEL(nick, channel) (":ft_irc.1337 443 " + (nick) + " " + (channel) + " :is already on channel" + ENDL)

// 403 ERR_NOSUCHCHANNEL - channel doesn't exist
#define ERR_NOSUCHCHANNEL(nick, channel) (":ft_irc.1337 403 " + (nick) + " " + (channel) + " :No such channel" + ENDL)

// 476 ERR_BADCHANMASK - invalid channel name
#define ERR_BADCHANMASK(nick, channel) (":ft_irc.1337 476 " + (nick) + " " + (channel) + " :Bad Channel Mask" + ENDL)

// 471 ERR_CHANNELISFULL - channel is full
#define ERR_CHANNELISFULL(nick, channel) (":ft_irc.1337 471 " + (nick) + " " + (channel) + " :Cannot join channel (+l)" + ENDL)

// 473 ERR_INVITEONLYCHAN - invite only channel
#define ERR_INVITEONLYCHAN(nick, channel) (":ft_irc.1337 473 " + (nick) + " " + (channel) + " :Cannot join channel (+i)" + ENDL)

// 475 ERR_BADCHANNELKEY - wrong channel key
#define ERR_BADCHANNELKEY(nick, channel) (":ft_irc.1337 475 " + (nick) + " " + (channel) + " :Cannot join channel (+k)" + ENDL)

// 412  ERR_BADCHANNELKEY - we dont have txt to send 
#define ERR_NOTEXTTOSEND(nick) (":ft_irc.1337 412 " + nick + " :No text to send" + ENDL)

// 411 ERR_NORECIPIENT - Returned by the PRIVMSG command to indicate the message wasn’t delivered because there was no recipient given.
#define ERR_NORECIPIENT(nick, command) (":ft_irc.1337 411 " + nick + " : No recipient given " + command + ENDL)

// 407 ERR_TOOMANYTARGETS - limit target 1 -> 20 in same time 
#define ERR_TOOMANYTARGETS(nick) (":ft_irc.1337 407 " + nick + " : too many targets " + ENDL)

// 401 ERR_NOSUCHCHANNEL -     "<client> <nickname> :No such nick/channel"
#define ERR_NOSUCHNICK(nick, channel_name)(":ft_irc.1337 407 " + nick + " " + channel_name + " :No such nick/channel" + ENDL)

// ERR_CANNOTSENDTOCHAN (404)   "<client> <channel> :Cannot send to channel"
#define ERR_CANNOTSENDTOCHAN(nick, Channel_name) (":ft_irc.1337 404" + nick + " " + Channel_name + " :Cannot send to channel" + ENDL)
#define ERR_CHANOPRIVSNEEDED(nick, channel) (":ft_irc.1337 475 " + (nick) + " " + (channel) + " :You're not channel operator" + ENDL)
#endif