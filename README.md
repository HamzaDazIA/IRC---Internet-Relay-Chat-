# ft_irc

**A C++98 IRC server built as part of the 42 curriculum.**

The server handles multiple TCP clients with non-blocking sockets and `poll`. Clients can register, join channels, exchange messages, and manage channels through operator commands. A separate bonus bot provides simple recommendations.

## Features

| Area | Implemented commands |
| --- | --- |
| Connection registration | `PASS`, `NICK`, `USER` |
| Channels and messaging | `JOIN`, `PRIVMSG`, `TOPIC` |
| Channel administration | `KICK`, `INVITE`, `MODE` |

The project implements a subset of IRC rather than the complete protocol.

## Build

Use a POSIX environment such as Linux or macOS with Make and a C++ compiler.

```bash
git clone https://github.com/HamzaDazIA/IRC---Internet-Relay-Chat-.git
cd IRC---Internet-Relay-Chat-
make
```

The Makefile uses `-std=c++98`, `-Wall -Wextra -Werror`, and AddressSanitizer. Your compiler must support `-fsanitize=address`.

| Command | Result |
| --- | --- |
| `make` | Build `ircserv` |
| `make bonus` | Build `bot` |
| `make clean` | Remove object files |
| `make fclean` | Remove objects and both executables |
| `make re` | Rebuild the server and bot |

## Start the server

```bash
./ircserv 6667 localpass
```

The arguments are a listening port and a nonempty connection password.

## Connect and chat

With irssi installed, connect from another terminal:

```bash
irssi -c 127.0.0.1 -p 6667 -w localpass
```

Inside the IRC client:

```text
/join #general
/msg #general Hello from ft_irc!
/topic #general A place to talk about systems programming
```

Connect a second client to the same channel to exchange messages.

### Inspect the protocol with Netcat

Open an interactive connection:

```bash
nc -C 127.0.0.1 6667
```

For Netcat versions supporting `-C`, this sends CRLF line endings. Enter each command on its own line:

```text
PASS localpass
NICK hamza
USER hamza 0 * :Hamza
JOIN #general
PRIVMSG #general :Hello from a raw TCP client!
```

If your Netcat version does not support `-C`, use an IRC client or another TCP tool that can send CRLF-terminated lines.

## Bonus bot

Keep the server running, then build and connect the bot:

```bash
make bonus
./bot 127.0.0.1 6667 localpass
```

The bot uses the nickname `sal3os` and joins `#general`. Its command handler includes `HELP`, `MOVIE`, `GAME`, and `MUSICS`. The `JOCK` command is a placeholder response.

## Repository layout

| Directory | Purpose |
| --- | --- |
| [Server/](Server/) | Listening socket, event loop, client lifecycle |
| [Server/Commands/](Server/Commands/) | IRC command implementations |
| [Client/](Client/) | Client state |
| [channel/](channel/) | Channel membership and operator state |
| [Bonus/](Bonus/) | Bot executable |
| [helper_functions/](helper_functions/) | Shared parsing and utility functions |

## Learning focus

TCP sockets, non-blocking I/O, event multiplexing, protocol parsing, client state, and C++98 design.

## Resources and AI usage

- [RFC 1459 — Internet Relay Chat Protocol](https://datatracker.ietf.org/doc/html/rfc1459)
- [RFC 2812 — IRC Client Protocol](https://datatracker.ietf.org/doc/html/rfc2812)
- [Beej's Guide to Network Programming](https://beej.us/guide/bgnet/)

The existing project documentation records AI assistance for learning networking concepts, IRC message formats, and documentation formatting. This README refresh also used AI assistance and was checked against the repository's source and build files.
