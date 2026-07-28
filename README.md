# ft_irc - 𝐀𝐲𝐳𝐨𝐧 


## 📂 Project Architecture & File Structure

```text
ft_irc/
├── Makefile
├── README.md
├── include/                # Class definitions and headers
│   ├── Channel.hpp         # Group communication and channel-mode flags state
│   ├── Client.hpp          # User authentication state, credentials, and buffers
│   ├── Commands.hpp        # Execution signatures for incoming text commands
│   ├── Server.hpp          # Master socket, poll array configuration, and loop routing
│   └── Utils.hpp           # Helpers for parsing strings and manipulating tokens
└── src/                    # Source code implementations
│   ├── Channel.cpp         # Channel membership and operator rule logic
│   ├── Client.cpp          # Client networking context and session properties
│   ├── Main.cpp            # Entry point, arguments parsing, and signal management
│   ├── Server.cpp          # Core socket configuration and non-blocking event-loop
│   ├── Utils.cpp           # Tokenizing, sub-string matching, and text validation
│   └── Commands/           # Modularized command processing engine
│       ├── CmdAuthenticate.cpp # PASS, NICK, USER processing
│       ├── CmdChannel.cpp      # JOIN, KICK, INVITE, TOPIC, MODE execution
│       └── CmdMessage.cpp       # PRIVMSG routing logic
└── bot/
    ├── Makefile
    ├── include/
    │   ├── Bot.hpp
    │   ├── IRCMessage.hpp
    │   └── BotUtils.hpp
    │
    └── src/
        ├── Main.cpp
        ├── Bot.cpp
        ├── IRCMessage.cpp
        └── BotUtils.cpp
```

## Branch 1: Core Infrastructure(noaziki)
- Server
- Bot
- Authentication

## Branch 2: Channel Management(aessaber)
- Join
- Invite
- Kick
- Quit

## Branch 3: Communication & Modes(melkess)
- Mode
- Topic
- Privmsg
- File transfer

## Noaziki Architecture Blueprint
```
                     +----------------------------+
                     |         Main Loop          | <-- Signals (SIGINT)
                     |   (poll / select / kqueue) |
                     +--------------+-------------+
                                    |
            +-----------------------+-----------------------+
            | POLLIN on Server Socket                       | POLLIN on Client Socket
            v                                               v
+-----------------------+                       +------------------------+
| accept() New Client   |                       | recv() Raw Packet Data |
| Set Non-blocking      |                       | Append to User Buffer  |
| Create Client Instance|                       +-----------+------------+
+-----------------------+                                   |
                                                            v
                                                +------------------------+
                                                | Extract Full Lines     | (Split by \r\n) 
                                                | Loop Through Commands  |
                                                +-----------+------------+
                                                            |
                                                            v
                                                +------------------------+
                                                | Command Parser /       | (Executes PASS, NICK,
                                                | Authentication Engine  |  USER, PRIVMSG...)
                                                +------------------------+
```
