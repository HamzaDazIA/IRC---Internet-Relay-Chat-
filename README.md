# 🌐 ft_irc — Internet Relay Chat Server

> An IRC server built from scratch in **C++98**, using **non-blocking I/O** and **`poll()`** for multiplexed client handling. Connect with any standard IRC client (irssi, HexChat, WeeChat, LimeChat, etc.).

---

## 📖 Table of Contents

- [Overview](#overview)
- [How to Build & Run](#how-to-build--run)
- [Architecture & Code Logic](#architecture--code-logic)
  - [Project Structure](#project-structure)
  - [Server Lifecycle](#server-lifecycle)
  - [Client Connection Flow](#client-connection-flow)
  - [Registration Flow (PASS → NICK → USER)](#registration-flow-pass--nick--user)
  - [Command Processing Pipeline](#command-processing-pipeline)
  - [Class Diagram](#class-diagram)
- [Concepts & Resources](#concepts--resources)
  - [1. Socket Programming](#1-socket-programming)
  - [2. Non-Blocking I/O & fcntl](#2-non-blocking-io--fcntl)
  - [3. I/O Multiplexing with poll()](#3-io-multiplexing-with-poll)
  - [4. IRC Protocol (RFC 2812)](#4-irc-protocol-rfc-2812)
  - [5. TCP/IP & Client-Server Model](#5-tcpip--client-server-model)
  - [6. Signal Handling](#6-signal-handling)
  - [7. C++98 OOP & Polymorphism](#7-c98-oop--polymorphism)
  - [8. IRC Numeric Reply Codes](#8-irc-numeric-reply-codes)
- [What Is Currently Implemented](#what-is-currently-implemented)
- [What Needs To Be Added To Complete The Project](#what-needs-to-be-added-to-complete-the-project)
  - [🔴 Mandatory Features](#-mandatory-features)
  - [🟡 Important Improvements](#-important-improvements)
  - [🟢 Bonus Features](#-bonus-features)
- [Testing](#testing)
- [Useful Links & Videos](#useful-links--videos)

---

## Overview

This is a **42 School ft_irc** project. The goal is to implement an IRC server that:
- Handles **multiple clients simultaneously** without forking (using `poll()`).
- Follows the **IRC protocol (RFC 2812 / RFC 1459)**.
- Is written in **C++98** (no Boost, no external libraries).
- Works with real IRC clients like **irssi**, **HexChat**, or **WeeChat**.

---

## How to Build & Run

```bash
# Compile
make

# Run the server
./DEmoserver <port> <password>

# Example
./DEmoserver 6667 mypassword

# Connect with irssi
irssi -c 127.0.0.1 -p 6667 -w mypassword

# Connect with netcat (for testing)
nc -C 127.0.0.1 6667
```

**Arguments:**
| Argument   | Description                              |
|------------|------------------------------------------|
| `port`     | Port number (0–65535) the server listens on |
| `password` | Connection password clients must provide  |

---

## Architecture & Code Logic

### Project Structure

```
├── main.cpp                        # (reference/learning file - not compiled)
├── Makefile                        # Build system (C++98, -Wall -Wextra -Werror)
│
├── Server/
│   ├── main.cpp                    # ✅ ENTRY POINT - parses args, creates Server, calls start_server()
│   ├── Server.hpp                  # Server class declaration + IRC error macros (ERR_*)
│   ├── Server.cpp                  # Core server logic: socket, poll loop, client management
│   │
│   └── Commands/                   # Command Pattern (polymorphism)
│       ├── Command.hpp             # Abstract base class with pure virtual execute()
│       ├── Command.cpp             # Base class implementation
│       ├── PASS/
│       │   ├── Pass.hpp            # PASS command - password authentication
│       │   └── Pass.cpp
│       ├── NICK/
│       │   ├── Nick.hpp            # NICK command - set/change nickname
│       │   └── Nick.cpp
│       └── USER/
│           ├── User.hpp            # USER command - set username/realname
│           └── User.cpp
│
├── Client/
│   ├── Client.hpp                  # Client class - stores fd, nick, user, auth state, buffer
│   └── Client.cpp
│
├── channel/
│   ├── channel.hpp                 # Channel class (🚧 NOT YET IMPLEMENTED)
│   └── channel.cpp
│
└── helper_functions/
    ├── help.hpp                    # Utility functions: trim, split, nick_name, clear_string
    └── help.cpp
```

### Server Lifecycle

```
main() in Server/main.cpp
    │
    ├── 1. Validate arguments (port + password)
    ├── 2. signal(SIGPIPE, SIG_IGN)  ← Prevent crash when client disconnects during send()
    ├── 3. Create Server(port, password)
    └── 4. server.start_server()
              │
              ├── socket()     → Create TCP socket (AF_INET, SOCK_STREAM)
              ├── setsockopt() → SO_REUSEADDR (reuse port immediately after restart)
              ├── bind()       → Bind to 0.0.0.0:<port> (accept from any interface)
              ├── listen()     → Start listening (backlog = SOMAXCONN)
              ├── poll()       → Add server_fd to pollfd vector
              │
              └── 🔄 MAIN EVENT LOOP (while true):
                    │
                    ├── poll(fds, nfds, -1)      ← Block until activity on any fd
                    │
                    ├── if event on server_fd:
                    │     └── handelNewClient()   ← accept() + set non-blocking + add to poll + create Client
                    │
                    └── if event on client_fd:
                          └── handelClient()
                                ├── recv() data → append to client buffer
                                ├── handelBuffer() → extract complete lines (ending with \n)
                                │     └── handelCommand() → parse & dispatch to PASS/NICK/USER
                                │
                                ├── On disconnect (recv=0) → throw -1 → cleanup
                                └── On error (recv<0) → handle EAGAIN or disconnect
```

### Client Connection Flow

```
┌──────────┐         ┌──────────────┐
│  CLIENT   │         │   SERVER      │
│ (irssi)   │         │  (ft_irc)     │
└────┬─────┘         └──────┬───────┘
     │                       │
     │──── TCP connect ─────►│  accept() → new fd → add to poll()
     │                       │  Client object created (authenticated=false, registered=false)
     │                       │
     │── PASS mypassword ──►│  ✅ authenticated = true
     │                       │
     │── NICK hamza ───────►│  ✅ Validate + store nickname in nicknames set
     │                       │
     │── USER hamza 0 * ──►│  ✅ username + realname set
     │    :Hamza Real        │     IF (nick != "" && user != "") → registered = true
     │                       │
     │◄── :ft_irc.1337 001 ─│  RPL_WELCOME   "Welcome to the ft_irc Network"
     │◄── :ft_irc.1337 002 ─│  RPL_YOURHOST  "Your host is ft_irc.1337"
     │◄── :ft_irc.1337 003 ─│  RPL_CREATED   "This server was created..."
     │◄── :ft_irc.1337 004 ─│  RPL_MYINFO    server info + modes
     │                       │
     │   ✅ REGISTRATION     │
     │      COMPLETE         │
     └───────────────────────┘
```

### Registration Flow (PASS → NICK → USER)

The IRC registration requires 3 commands in a specific order:

| Step | Command | What It Does | Error If Failed |
|------|---------|-------------|-----------------|
| 1 | `PASS <password>` | Authenticate with server password | `464 ERR_PASSWDMISMATCH` → disconnect |
| 2 | `NICK <nickname>` | Set client nickname (unique, validated) | `431` no nick, `432` bad format, `433` in use |
| 3 | `USER <user> <host> <server> <realname>` | Set username and realname | `461 ERR_NEEDMOREPARAMS` |

**Key Rules:**
- `PASS` must come first — all other commands return `464` if not authenticated.
- `NICK` validates: no digits at start, only `[a-zA-Z0-9][\]``_^{|}-` allowed.
- `USER` needs exactly 4 parameters after the command name.
- Registration completes when **both** nickname AND username are set → welcome messages (001–004) are sent.

### Command Processing Pipeline

```
Raw data from recv()
        │
        ▼
   Client Buffer (accumulates partial data)
        │
        ▼
   handelBuffer() — splits on '\n' to get complete commands
        │
        ▼
   Help::trim() — remove whitespace/\r\n
        │
        ▼
   Help::split_command() — tokenize: ["NICK", "hamza"]
        │                              special: ':' prefix = rest of line as one arg
        ▼
   handelCommand() — dispatch chain:
        │
        ├── Is it "CAP"? → send 421 ERR_UNKNOWNCOMMAND (we don't support capability negotiation)
        ├── nick.execute() → returns 0 if handled, 1 if not this command
        ├── pass.execute() → returns 0 if handled, 1 if not this command
        ├── user.execute() → returns 0 if handled, 1 if not this command
        └── none matched?  → send 421 ERR_UNKNOWNCOMMAND
```

### Class Diagram

```
                    ┌──────────────────┐
                    │     Server       │
                    ├──────────────────┤
                    │ - port           │
                    │ - password       │
                    │ - fds: pollfd[]  │
                    │ - clients: map   │◄──── map<int, Client>  (fd → Client)
                    │ - nicknames: set │◄──── set<string> (unique nicknames)
                    ├──────────────────┤
                    │ + start_server() │
                    │ + handelNewClient│
                    │ + handelClient   │
                    │ + handelBuffer   │
                    │ + handelCommand  │
                    │ + wellcomeMSG    │
                    └────────┬─────────┘
                             │ uses
                             ▼
                    ┌──────────────────┐
                    │  Command (ABC)   │◄─── Abstract Base Class
                    ├──────────────────┤
                    │ # lower: string  │
                    │ # upper: string  │
                    │ # server: Server*│
                    ├──────────────────┤
                    │ + execute() = 0  │◄─── Pure Virtual
                    └──────┬───────────┘
              ┌────────────┼────────────┐
              ▼            ▼            ▼
        ┌──────────┐ ┌──────────┐ ┌──────────┐
        │   Pass   │ │   Nick   │ │   User   │
        ├──────────┤ ├──────────┤ ├──────────┤
        │execute() │ │execute() │ │execute() │
        │checkPASS │ │parsingNK │ │          │
        └──────────┘ └──────────┘ └──────────┘

                    ┌──────────────────┐
                    │     Client       │
                    ├──────────────────┤
                    │ - fd: int        │
                    │ - nickname       │
                    │ - username       │
                    │ - realname       │
                    │ - buffer         │
                    │ - authenticated  │
                    │ - registered     │
                    └──────────────────┘

                    ┌──────────────────┐
                    │   Help (static)  │
                    ├──────────────────┤
                    │ + trim()         │
                    │ + split_command()│
                    │ + nick_name()    │
                    │ + clear_string() │
                    └──────────────────┘
```

---

## Concepts & Resources

### 1. Socket Programming

The foundation of network communication. A **socket** is an endpoint for sending/receiving data.

**Key functions used in this project:**
| Function | Purpose |
|----------|---------|
| `socket()` | Create a new socket (TCP = `SOCK_STREAM`) |
| `bind()` | Assign address + port to socket |
| `listen()` | Mark socket as passive (accepting connections) |
| `accept()` | Accept incoming client connection → new fd |
| `send()` | Send data to a connected client |
| `recv()` | Receive data from a connected client |
| `close()` | Close a file descriptor |

**📚 Resources:**
- [Beej's Guide to Network Programming](https://beej.us/guide/bgnet/) — **THE** best resource for socket programming in C/C++
- [IBM - Socket Programming](https://www.ibm.com/docs/en/i/7.5?topic=programming-how-sockets-work)
- [GeeksForGeeks - Socket Programming in C](https://www.geeksforgeeks.org/socket-programming-cc/)
- [YouTube - Socket Programming Tutorial](https://www.youtube.com/watch?v=gntyAFoZp-E)
- Man pages: `man 2 socket`, `man 2 bind`, `man 2 listen`, `man 2 accept`, `man 2 send`, `man 2 recv`

---

### 2. Non-Blocking I/O & fcntl

By default, socket operations (accept, recv, send) **block** — they freeze the program until data arrives. **Non-blocking mode** makes them return immediately with `EAGAIN`/`EWOULDBLOCK` if no data is ready.

```c
// How this project sets non-blocking:
int flags = fcntl(fd, F_GETFL, 0);     // Get current flags
fcntl(fd, F_SETFL, flags | O_NONBLOCK); // Add O_NONBLOCK flag
```

**Why it matters:** Without non-blocking, the server would freeze serving one client while others wait.

**📚 Resources:**
- [Beej's Guide - Blocking](https://beej.us/guide/bgnet/html/#blocking)
- [Linux man page - fcntl(2)](https://man7.org/linux/man-pages/man2/fcntl.2.html)
- [YouTube - Blocking vs Non-Blocking I/O](https://www.youtube.com/watch?v=6YDMPmfQYYI)
- [IBM - Nonblocking I/O and select()](https://www.ibm.com/docs/en/i/7.5?topic=programming-example-nonblocking-io-select)

---

### 3. I/O Multiplexing with poll()

`poll()` monitors multiple file descriptors simultaneously. It blocks until **one or more fds** have activity (data to read, client connected, etc.).

```c
// How this project uses poll():
struct pollfd fds[MAX];
fds[0].fd = server_fd;       // Monitor server socket
fds[0].events = POLLIN;       // Watch for incoming data
fds[1].fd = client1_fd;       // Monitor client
fds[1].events = POLLIN;

poll(fds, nfds, -1);          // -1 = block indefinitely

if (fds[0].revents & POLLIN)  // Server: new client connecting
if (fds[1].revents & POLLIN)  // Client: data available to read
```

**poll() vs select() vs epoll():**
| Feature | `select()` | `poll()` | `epoll()` |
|---------|----------|---------|---------|
| Max FDs | 1024 (FD_SETSIZE) | Unlimited | Unlimited |
| Performance | O(n) scan | O(n) scan | O(1) event-driven |
| Portability | POSIX | POSIX | Linux only |

We use `poll()` for POSIX compatibility and no fd limit.

**📚 Resources:**
- [Beej's Guide - poll()](https://beej.us/guide/bgnet/html/#poll)
- [Linux man page - poll(2)](https://man7.org/linux/man-pages/man2/poll.2.html)
- [YouTube - I/O Multiplexing Explained](https://www.youtube.com/watch?v=dEHZb9JsmOU)
- [Julia Evans - poll vs epoll](https://jvns.ca/blog/2017/06/03/async-io-on-linux--select--poll--and-epoll/)

---

### 4. IRC Protocol (RFC 2812)

IRC (Internet Relay Chat) is a text-based protocol over TCP. Every message follows this format:

```
:<prefix> <command> <params> :<trailing>\r\n
```

**Example messages:**
```
PASS secretpassword\r\n
NICK hamza\r\n
USER hamza 0 * :Hamza Real Name\r\n
JOIN #general\r\n
PRIVMSG #general :Hello everyone!\r\n
```

**Important:** Every IRC message ends with `\r\n` (carriage return + line feed).

**📚 Resources:**
- [RFC 2812 - IRC Client Protocol](https://datatracker.ietf.org/doc/html/rfc2812) — **Official specification** (read sections 1-3)
- [RFC 1459 - Original IRC Protocol](https://datatracker.ietf.org/doc/html/rfc1459)
- [Modern IRC Documentation](https://modern.ircdocs.horse/) — **Best modern reference** (cleaner than the RFCs)
- [IRC Protocol Summary - chirc](http://chi.cs.uchicago.edu/chirc/irc.html) — Great simplified overview
- [YouTube - How IRC Works](https://www.youtube.com/watch?v=oP3dFMoEXcI)

---

### 5. TCP/IP & Client-Server Model

IRC runs over **TCP** (Transmission Control Protocol) which guarantees:
- **Reliable delivery** — data arrives in order, no loss
- **Connection-oriented** — 3-way handshake (SYN → SYN-ACK → ACK)
- **Stream-based** — data is a continuous stream (you must handle message boundaries with `\r\n`)

```
┌────────┐     TCP 3-Way Handshake     ┌────────┐
│ Client │ ────── SYN ──────────────► │ Server │
│        │ ◄───── SYN+ACK ──────────  │        │
│        │ ────── ACK ──────────────► │        │
│        │                             │        │
│        │ ═══ Connection Established ═│        │
│        │ ────── Data (IRC cmds) ──► │        │
│        │ ◄───── Data (replies) ────  │        │
└────────┘                             └────────┘
```

**📚 Resources:**
- [Khan Academy - TCP/IP](https://www.khanacademy.org/computing/computers-and-internet/xcae6f4a7ff015e7d:the-internet/xcae6f4a7ff015e7d:transporting-packets/a/transmission-control-protocol--tcp)
- [YouTube - TCP 3-Way Handshake](https://www.youtube.com/watch?v=xMtP5ZB3wSk)
- [GeeksForGeeks - TCP/IP Model](https://www.geeksforgeeks.org/tcp-ip-model/)

---

### 6. Signal Handling

```c
signal(SIGPIPE, SIG_IGN);
```

**Why?** When you `send()` data to a client that already disconnected, the OS sends `SIGPIPE` to your process, which **kills it by default**. We ignore `SIGPIPE` so the server doesn't crash — instead, `send()` returns -1 and we handle it gracefully.

**📚 Resources:**
- [Linux man page - signal(7)](https://man7.org/linux/man-pages/man7/signal.7.html)
- [Stack Overflow - Why SIGPIPE exists](https://stackoverflow.com/questions/108183/how-to-prevent-sigpipes-or-handle-them-properly)

---

### 7. C++98 OOP & Polymorphism

This project uses the **Command Pattern** with polymorphism:

```
Command (abstract base class)
    │
    ├── execute() = 0   ← pure virtual function
    │
    ├── Pass::execute()  ← handles "PASS" command
    ├── Nick::execute()  ← handles "NICK" command
    └── User::execute()  ← handles "USER" command
```

Each command class overrides `execute()`. The server creates command objects and calls them in a chain, making it easy to add new commands.

**📚 Resources:**
- [LearnCpp - Virtual Functions](https://www.learncpp.com/cpp-tutorial/virtual-functions/)
- [Refactoring Guru - Command Pattern](https://refactoring.guru/design-patterns/command)
- [GeeksForGeeks - Polymorphism in C++](https://www.geeksforgeeks.org/polymorphism-in-c/)

---

### 8. IRC Numeric Reply Codes

The server sends numeric codes to clients. Currently implemented:

| Code | Name | When |
|------|------|------|
| `001` | RPL_WELCOME | Registration successful |
| `002` | RPL_YOURHOST | Server host info |
| `003` | RPL_CREATED | Server creation date |
| `004` | RPL_MYINFO | Server info + available modes |
| `421` | ERR_UNKNOWNCOMMAND | Unrecognized command sent |
| `431` | ERR_NONICKNAMEGIVEN | NICK without parameter |
| `432` | ERR_ERRONEUSNICKNAME | Invalid nickname format |
| `433` | ERR_NICKNAMEINUSE | Nickname already taken |
| `461` | ERR_NEEDMOREPARAMS | Not enough parameters |
| `462` | ERR_ALREADYREGISTERED | Trying to re-register |
| `464` | ERR_PASSWDMISMATCH | Wrong password |

**📚 Resources:**
- [IRC Numeric Replies - Full List](https://modern.ircdocs.horse/#numerics)
- [RFC 2812 Section 5 - Replies](https://datatracker.ietf.org/doc/html/rfc2812#section-5)

---

## What Is Currently Implemented

- [x] TCP server socket with `poll()` event loop
- [x] Non-blocking I/O for all file descriptors
- [x] Multiple simultaneous clients
- [x] Message buffering (handles partial `recv()` data)
- [x] Command parsing pipeline (split on `\n`, tokenize, dispatch)
- [x] **PASS** command — password authentication
- [x] **NICK** command — nickname validation, uniqueness check, change
- [x] **USER** command — username/realname registration
- [x] Welcome messages (001–004) on successful registration
- [x] IRC error codes (421, 431, 432, 433, 461, 462, 464)
- [x] Client cleanup on disconnect (remove from poll, clients map, nicknames set)
- [x] `SIGPIPE` handling
- [x] Command pattern with polymorphism (abstract `Command` base class)
- [x] CAP command rejection (sends 421)

---

## What Needs To Be Added To Complete The Project

### 🔴 Mandatory Features

These are **required** by the 42 ft_irc subject:

#### 1. Channel System (JOIN, PART, TOPIC, NAMES)
The `Channel` class is currently empty. You need:

```
JOIN #channel       → Join/create a channel
PART #channel       → Leave a channel
TOPIC #channel      → View/set channel topic
NAMES #channel      → List users in a channel
```

**What to implement:**
- `Channel` class with: name, topic, member list, operator list, modes, invite list
- Channels stored in `Server` as `std::map<std::string, Channel>`
- Broadcast messages to all channel members

**📚 Resources:**
- [RFC 2812 Section 3.2 - Channel Operations](https://datatracker.ietf.org/doc/html/rfc2812#section-3.2)
- [Modern IRC - JOIN](https://modern.ircdocs.horse/#join-message)

---

#### 2. Messaging (PRIVMSG, NOTICE)
```
PRIVMSG <target> :<message>   → Send message to user or channel
NOTICE <target> :<message>    → Same but no auto-reply expected
```

**What to implement:**
- Send to a user (find by nickname → send to their fd)
- Send to a channel (broadcast to all members except sender)
- Error `401 ERR_NOSUCHNICK` if target doesn't exist
- Error `404 ERR_CANNOTSENDTOCHAN` if not in channel

**📚 Resources:**
- [RFC 2812 Section 3.3 - Sending Messages](https://datatracker.ietf.org/doc/html/rfc2812#section-3.3)
- [Modern IRC - PRIVMSG](https://modern.ircdocs.horse/#privmsg-message)

---

#### 3. Channel Operator Commands (KICK, INVITE, MODE)
```
KICK #channel user :reason     → Remove user from channel
INVITE user #channel           → Invite user to channel
MODE #channel +/-flags         → Set channel modes
```

**Channel modes to implement:**
| Mode | Flag | Description |
|------|------|-------------|
| Invite-only | `+i` / `-i` | Only invited users can join |
| Topic lock | `+t` / `-t` | Only operators can change topic |
| Password | `+k` / `-k` | Channel requires a password to join |
| User limit | `+l` / `-l` | Limit max users in channel |
| Operator | `+o` / `-o` | Give/take operator privilege |

**📚 Resources:**
- [RFC 2812 Section 3.2.2 - Channel Modes](https://datatracker.ietf.org/doc/html/rfc2812#section-3.2)
- [Modern IRC - MODE](https://modern.ircdocs.horse/#mode-message)
- [Modern IRC - Channel Modes](https://modern.ircdocs.horse/#channel-modes)

---

#### 4. QUIT Command
```
QUIT :Goodbye message     → Disconnect from server
```
- Notify all channels the user was in
- Clean up client resources

---

#### 5. PING / PONG (Keep-Alive)
```
PING :token     → Server or client sends to check if other side is alive
PONG :token     → Response to PING (echo back the token)
```
- Many IRC clients send `PING` automatically
- Without this, clients like irssi will think the server is dead

**📚 Resources:**
- [Modern IRC - PING](https://modern.ircdocs.horse/#ping-message)

---

### 🟡 Important Improvements

#### 6. Proper Client Disconnection & Cleanup
- When a client disconnects, notify all channels they were in
- Send `QUIT` message to other users
- Remove from all channel member/operator lists

#### 7. Nickname Change Notification
- When a user changes their NICK, broadcast `:oldnick!user@host NICK :newnick` to all channels they share

#### 8. WHO / WHOIS Commands
```
WHO #channel          → List info about channel members
WHOIS nickname        → Get info about a user
```

#### 9. Error Handling Improvements
- Replace `throw int` with proper exception classes or enums
- Add error checking on all `send()` calls in `wellcomeMSG()`
- Handle buffer overflow (limit buffer size)

#### 10. Message Prefix
- Prefix server replies with proper `:nick!user@host` format
- This is required for most IRC clients to work correctly

---

### 🟢 Bonus Features

These are **optional** but give bonus points:

#### 11. File Transfer (DCC)
- Allow clients to send files to each other using DCC protocol

#### 12. Bot
- Implement a simple bot (e.g., a bot that responds to `!time`, `!help`, etc.)

---

## Testing

### Using irssi:
```bash
# Connect
irssi -c 127.0.0.1 -p 6667 -w mypassword

# Once connected, test commands:
/nick testuser
/join #general
/msg #general Hello World
/msg othernick Private message
/topic #general New Topic
/kick #general baduser
/mode #general +i
/quit
```

### Using netcat (raw protocol testing):
```bash
nc -C 127.0.0.1 6667
PASS mypassword
NICK testuser
USER testuser 0 * :Test User
JOIN #general
PRIVMSG #general :Hello!
QUIT :Bye
```

### Using multiple clients:
Open multiple terminal windows with different `nc` or `irssi` sessions to test:
- Nickname uniqueness
- Channel messaging broadcast
- Operator commands
- Simultaneous connections

---

## Useful Links & Videos

### 📹 Video Tutorials
| Topic | Link |
|-------|------|
| Socket Programming in C | [YouTube](https://www.youtube.com/watch?v=gntyAFoZp-E) |
| Building an IRC Server | [YouTube - Jacob Sorber](https://www.youtube.com/watch?v=Lq-yz1DP8To) |
| poll() explained | [YouTube](https://www.youtube.com/watch?v=dEHZb9JsmOU) |
| TCP/IP Explained | [YouTube](https://www.youtube.com/watch?v=xMtP5ZB3wSk) |
| Non-Blocking I/O | [YouTube](https://www.youtube.com/watch?v=6YDMPmfQYYI) |

### 📖 Documentation & Guides
| Resource | Link |
|----------|------|
| **Beej's Network Guide** (MUST READ) | [beej.us/guide/bgnet](https://beej.us/guide/bgnet/) |
| RFC 2813 - IRC Protocol | [datatracker.ietf.org](https://datatracker.ietf.org/doc/html/rfc2812) |
| Modern IRC Docs (easier to read) | [modern.ircdocs.horse](https://modern.ircdocs.horse/) |
| chirc - IRC Project Guide | [chi.cs.uchicago.edu](http://chi.cs.uchicago.edu/chirc/irc.html) |
| IRC Numerics Reference | [modern.ircdocs.horse/#numerics](https://modern.ircdocs.horse/#numerics) |
| 43 ft_irc Subject | Check your 42 intra |

### 🛠️ Testing Tools
| Tool | Purpose |
|------|---------|
| `irssi` | Full IRC client for testing |
| `nc -C` (netcat) | Raw TCP testing (`-C` adds `\r\n`) |
| `HexChat` | GUI IRC client |
| `WeeChat` | Terminal IRC client |
| `Wireshark` | Inspect TCP/IRC packets on the wire |

---

## Authors

- [HamzaDazIA](https://github.com/HamzaDazIA)

---

> **Note:** This project follows the 43 School norm. Written in C++98 with no external libraries.
