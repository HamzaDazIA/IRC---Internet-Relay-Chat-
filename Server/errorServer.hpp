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
#define ERR_ALREADYREGISTERED(nick) (":ft_irc.1337 462 " + nick + " :You may not reregister" + ENDL)

// 433 ERR_NICKNAMEINUSE - Returned when nickname is already taken by another client
// Format: "<client> <nick> <newnick> :Nickname is already in use"
#define ERR_NICKNAMEINUSE(nick, newnick) (":ft_irc.1337 433 " + (nick) + " " + (newnick) + " :Nickname is already in use" + ENDL)

// 431 ERR_NONICKNAMEGIVEN - Returned when NICK command is sent without a nickname parameter
#define ERR_NONICKNAMEGIVEN(nick) (":ft_irc.1337 431 " + nick + " :No nickname given" + ENDL)

// 432 ERR_ERRONEUSNICKNAME - Returned when nickname contains invalid characters or format
// Format: "<client> <nick> <newnick> :Erroneous nickname"
#define ERR_ERRONEUSNICKNAME(nick, newnick) (":ft_irc.1337 432 " + (nick) + " " + (newnick) + " :Erroneous nickname" + ENDL)

// 451 ERR_NOTREGISTERED - Returned when client tries to execute a command that requires registration before completing registration
#define ERR_NOTREGISTERED(nick) (":ft_irc.1337 451 " + (nick) + " :You have not registered" + ENDL)


// 443 ERR_USERONCHANNEL - client already in channel
// Format: "<client> <nick> <user> <channel> :is already on channel"
#define ERR_USERONCHANNEL(nick, user, channel) (":ft_irc.1337 443 " + (nick) + " " + (user) + " " + (channel) + " :is already on channel" + ENDL)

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

// 412 ERR_NOTEXTTOSEND - Returned when no text is given to send
#define ERR_NOTEXTTOSEND(nick) (":ft_irc.1337 412 " + nick + " :No text to send" + ENDL)

// 411 ERR_NORECIPIENT - Returned by the PRIVMSG command to indicate the message wasn’t delivered because there was no recipient given.
#define ERR_NORECIPIENT(nick, command) (":ft_irc.1337 411 " + (nick) + " :No recipient given (" + (command) + ")" + ENDL)


// 407 ERR_TOOMANYTARGETS - too many targets in a single command
// Format: "<client> <nick> <target> :Too many targets"
#define ERR_TOOMANYTARGETS(nick, target) (":ft_irc.1337 407 " + (nick) + " " + (target) + " :Too many targets" + ENDL)

// 401 ERR_NOSUCHNICK - "<client> <nickname> :No such nick/channel"
#define ERR_NOSUCHNICK(nick, target) (":ft_irc.1337 401 " + (nick) + " " + (target) + " :No such nick/channel" + ENDL)

// ERR_CANNOTSENDTOCHAN (404)   "<client> <channel> :Cannot send to channel"
#define ERR_CANNOTSENDTOCHAN(nick, Channel_name) (":ft_irc.1337 404 " + (nick) + " " + (Channel_name) + " :Cannot send to channel" + ENDL)
#define ERR_CHANOPRIVSNEEDED(nick, channel) (":ft_irc.1337 482 " + (nick) + " " + (channel) + " :You're not channel operator" + ENDL)
// ERR_USERNOTINCHANNEL (401)
#define ERR_USERNOTINCHANNEL(client, nick, channel) \
(":server 441 " + (client) + " " + (nick) + " " + (channel) + " :They aren't on that channel" + ENDL)

// --- Replies ---
#define REPLY_WELCOME(nick, hostname) ":" + hostname + " 001 " + nick + " :Welcome " + nick + " to the ft_irc network !\r\n"
#define REPLY_YOURHOST(nick, hostname) ":" + hostname + " 002 " + nick + " :Your host is " + hostname + " running version 1.0 !\r\n"
#define REPLY_CREATED(nick, hostname, formatted_time) ":" + hostname + " 003 " + nick + " :This server was created " + formatted_time + " !\r\n"
#define REPLY_NICKCHANGE(oldNick, nick, hostname) ":" + oldNick + "!~u@" + hostname + " NICK " + nick + "\r\n"
#define PART_REPLY(nickname, username, hostname, channel, reason) ":" + std::string(nickname) + "!~" + std::string(username) + "@" + std::string(hostname) + " PART " + std::string(channel) + " :" + reason + "\r\n"
#define RPL_AWAY(sender, username, hostname, message, nick_resever) ":" + std::string(sender) + "!~" + std::string(username) + "@" + std::string(hostname) + " PRIVMSG " + nick_resever + " :" + message + "\r\n"
#define REPLY_JOIN(nick, username, channelname, ipaddress) ":" + nick + "!~" + username + "@" + ipaddress + " JOIN " + channelname + "\r\n"
#define REPLY_TOPICDISPLAY(hostname, nick, channel, topic) ":" + hostname + " 332 " + nick + " " + channel + " :" + topic + "\r\n"
#define REPLY_TOPICWHOTIME(topicsetter, topic_time, nick, hostname, channelName) ":" + hostname + " 333 " + nick + " " + channelName + " " + topicsetter + "!~" + topicsetter + "@" + hostname + " " + topic_time + "\r\n"
#define REPLY_NAMREPLY(hostname, clients, channelname, nick) ":" + hostname + " 353 " + nick + " = " + channelname + " :" + clients + "\r\n"
#define REPLY_ENDOFNAMES(hostname, nick, channelname) ":" + hostname + " 366 " + nick + " " + channelname + " :END of /NAMES list\r\n"
#define REPLY_CREATIONTIME(hostname, channelName, nick, channel_time) ":" + hostname + " 329 " + nick + " " + channelName + " " + channel_time + "\r\n"
#define REPLY_CHANNELMODES(hostname, channelName, nick, channelmode) ":" + hostname + " 324 " + nick + " " + channelName + " " + channelmode + "\r\n"
#define REPLY_CHANNELMODES__(username, channelName, nick, channelmode) ":" + nick + "!~" + username + " MODE " + " " + channelName + " " + channelmode + "\r\n"
#define REPLY_INVITING(hostname, inviting, invited, channel) ":" + hostname + " 341 " + inviting + " " + invited + " " + channel + " :Inviting " + invited + " to " + channel + "\r\n"
#define REPLY_INVITE(nick, username, clienthostname, invited, channel) ":" + nick + "!" + username + "@" + clienthostname + " INVITE " + invited + " :" + channel + "\r\n"
#define REPLY_SETTOPIC(nick, uname, hostname, channel, topic) ":" + nick + "!~" + uname + "@" + hostname + " TOPIC " + channel + " :" + topic + "\r\n"
#define REPLY_YOUREOPER(hostname, nick) ":" + hostname + " 381 " + nick + " :You are now an IRC operator\r\n"
#define REPLY_KICK(kicker, username, host, channel, targetuser, reason) ":" + kicker + "!" + username + "@" + host + " KICK " + channel + " " + targetuser + " :" + reason + "\r\n"
#define RPL_NOTOPIC(nick, channel) (":ft_irc.1337 331 " + (nick) + " " + (channel) + " :No topic is set" + ENDL)
#define RPL_TOPIC(nick, channel, topic) (":ft_irc.1337 332 " + (nick) + " " + (channel) + " :" + (topic) + ENDL)

// --- Custom Errors (Using ERROR_ prefix) ---
#define ERROR_PASSWDMISMATCH(nick, hostname) ":" + hostname + " 464 " + nick + " :Password incorrect !\r\n"
#define ERROR_ALREADYREGISTERED(nick, hostname) ":" + hostname + " 462 " + nick + " :You are already registered !\r\n"
//#define ERROR_NOTREGISTERED(nick, hostname) ":" + hostname + " 451 " + nick + " :You have not registered !\r\n"
#define ERROR_ERRONEUSNICKNAME(nick, hostname) ":" + hostname + " 432 " + nick + " :Erroneus nickname !\r\n"
#define ERROR_NONICKNAMEGIVEN(nick, hostname) ":" + hostname + " 431 " + nick + " :No nickname given !\r\n"
#define ERROR_NICKNAMEINUSE(nick, hostname) ":" + hostname + " 433 " + nick + " :Nickname is already in use !\r\n"
#define ERROR_NEEDMOREPARAMS(nick, hostname) (std::string(":") + hostname + " 461 " + nick + " :Not enough parameters !\r\n")
#define ERROR_CHANNELISFULL(nick, channelName) (std::string(":") + nick + " 471 " + channelName + " :Cannot join channel (+l)\r\n")
#define ERROR_BADCHANNELKEY(nick, hostname, channelName) (std::string(":") + hostname + " 475 " + nick + " " + channelName + " :Cannot join channel (+K) - bad key\r\n")
#define ERROR_INVITEONLY(nick, channelName) ":" + nick + " 473 " + channelName + " :Cannot join channel (+i)\r\n"
#define ERROR_INVALIDMODEPARAM_LIMIT(channel, hostname, flag) ":" + hostname + " 696 " + channel + " " + flag + " * You must specify a parameter for the limit mode. Syntax: <limit>.\r\n"
#define ERROR_INVALIDMODEPARAM(channel, hostname, flag) ":" + hostname + " 696 " + channel + " " + flag + " * you must specifiy a parameter for the op mode. Syntax: <nick>.\r\n"
#define ERROR_INVALIDKEY(channel, hostname, key) ":" + hostname + " 525 " + channel + " :Key is not well-formed :`" + key + "`\r\n"
#define ERROR_INVALIDMODEPARAM__KEY(channel, hostname, flag) ":" + hostname + " 696 " + channel + " " + flag + " * You must specify a parameter for the key mode. Syntax: <key>.\r\n"
#define ERROR_USERNOTINCHANNEL(nick, user, channel) (":ft_irc.1337 441 " + (nick) + " " + (user) + " " + (channel) + " :They aren't on that channel" + ENDL)
#define ERROR_NOPRIVILEGES(nick, channel) (":ft_irc.1337 482 " + (nick) + " " + (channel) + " :You're not a channel operator" + ENDL)
#define ERROR_NOPRIVILEGES__(nick, channel, flag) (":ft_irc.1337 482 " + (nick) + " " + (channel) + " :You're not a channel operator to set channel mode " + (flag) + ENDL)
#define ERROR_NOTONCHANNEL(hostname, channel) ":" + hostname + " 442 " + channel + " " + ":You're not on that channel\r\n"
#define ERROR_NOSUCHCHANNEL(hostname, channel, nick) ":" + hostname + " 403 " + nick + " " + channel + " :No such channel\r\n"
#define ERROR_NOSUCHNICK(hostname, channel, argument) ":" + hostname + " 401 " + channel + " " + argument + " :No such nickname\r\n"
#define ERROR_USERONCHANNEL(hostname, channel, nick) ":" + hostname + " 443 " + nick + " " + channel + "  :is already on channel\r\n"
#define ERROR_UNKNOWNCOMMAND(nick, hostname, command) ":" + hostname + " 421 " + nick + " " + command + " :Unknown command\r\n"
#define ERROR_NEEDTOREGISTER(nick, hostname, command) ":" + hostname + " 422 " + nick + " " + command + " :You need to register before you can use that command\r\n"
#define ERROR_REALNAME(nick, hostname) ":" + hostname + " 423 " + nick + " :Error in realename !\r\n"

// --- Standard Errors (Modified signatures/values from original) ---
// 472 ERR_UNKNOWNMODE
#define ERR_UNKNOWNMODE(nick, character) (":ft_irc.1337 472 " + (nick) + " " + (character) + " :is unknown mode character to me" + ENDL)
#define ERR_NOTONCHANNEL(nick, channel) (":ft_irc.1337 442 " + (nick) + " " + (channel) + " :You're not on that channel" + ENDL)
#define ERR_KEYSET(hostname, channelname) ":" + hostname + " 467 " + channelname + " :Channel key already set\r\n"

// --- Messages ---
#define PRIVMSG_FORMAT(senderNick, senderUsername, senderHostname, receiver, message) ":" + senderNick + "!~" + senderUsername + "@" + senderHostname + " PRIVMSG " + receiver + " :" + message + "\r\n"
#endif