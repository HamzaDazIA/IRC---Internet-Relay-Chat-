*This project has been created as part of the 42 curriculum by <login1>, <login2>.*

# ft_irc (Internet Relay Chat Server)

## Description
ft_irc is a project from the 42 school curriculum that involves building a functional Internet Relay Chat (IRC) server from scratch in C++98. The goal of this project is to understand the inner workings of an IRC server format, handle concurrent client connections using I/O multiplexing (such as `poll`, `select`, or `epoll`), and implement core IRC protocol functionalities. This server allows users to connect, join channels, send private messages, and execute various IRC commands.

## Instructions

### Compilation
The project includes a `Makefile` to automate the compilation process. To compile the server, simply run:
```bash
make
```

### Execution
The server requires a port number and a connection password to start. Run the following command:
```bash
./ircserv <port> <password>
```
**Example:**
```bash
./ircserv 6667 mypassword
```

### Connect to the Server
You can connect to the server using any standard IRC client, such as irssi, WeeChat, or Netcat.
```bash
irssi -c 127.0.0.1 -p 6667 -w mypassword
```

## Resources
The development of this project relied heavily on the official documentation for the IRC protocol alongside various networking resources:
*   [RFC 1459: Internet Relay Chat Protocol](https://datatracker.ietf.org/doc/html/rfc1459)
*   [RFC 2812: Internet Relay Chat: Client Protocol](https://datatracker.ietf.org/doc/html/rfc2812)
*   [Beej's Guide to Network Programming](https://beej.us/guide/bgnet/)
*   **AI Usage:** AI was used to help grasp complex network programming paradigms (e.g. non-blocking I/O and multiplexing differences), assist in understanding the C++98 constraints, understand IRC message formats (prefix, parameters, trailing structure), and assist with boilerplate documentation formatting. It was not used to generate the core operational logic of the TCP server or the specific RFC command implementations.
