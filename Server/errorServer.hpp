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

#endif