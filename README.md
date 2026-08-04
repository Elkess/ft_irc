*This project has been created as part of the 42 curriculum by noaziki, aessaber and melkess.*

# ft_irc - Internet Relay Chat Server

An RFC-compliant Internet Relay Chat (IRC) server written in C++ 98. This project implements a fully functional, multi-client IRC server from scratch using non-blocking I/O multiplexing. It allows users to connect via official IRC clients, join channels, exchange messages, and manage channels with operator privileges.

---

## Table of Contents
- [Description](#description)
- [Visual Guide](#visual-guide)
- [Project Architecture and File Structure](#project-architecture-and-file-structure)
- [Team Contributions](#team-contributions)
- [Features](#features)
  - [Mandatory Part](#mandatory-part)
  - [Bonus Part](#bonus-part)
- [Instructions](#instructions)
  - [Compilation](#compilation)
  - [Execution](#execution)
  - [Connecting with a Client](#connecting-with-a-client)
- [Technical Architecture](#technical-architecture)
- [Resources and AI Disclosure](#resources-and-ai-disclosure)

---

## Description

The ft_irc project focuses on understanding low-level network socket programming, the TCP/IP protocol suite, and non-blocking I/O multiplexing using a single poll() loop (or system equivalent). 

The server acts as a central hub that manages incoming TCP client connections, parses the incoming IRC command streams (including handling fragmented or partial packets), and dispatches messages to appropriate recipients or channels.

---

## Visual Guide

To better understand the IRC protocol, socket programming, and the internal architecture of this project, we've created a comprehensive visual guide that explains everything from the networking concepts to the implementation details of our server.

### Architecture Overview

<p align="center">
  <img src="./visual_guide.png" alt="IRC Architecture & Socket Programming Visual Guide" width="100%">
</p>

For an interactive version of the diagram, open it in **tldraw**:

🔗 https://www.tldraw.com/p/R2ckV7zt6XUEgZdikje-A?d=v445.895.2506.1656.page

---

## Project Architecture and File Structure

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
│   ├── main.cpp            # Entry point, arguments parsing, and signal management
│   ├── Server.cpp          # Core socket configuration and non-blocking event-loop
│   ├── Utils.cpp           # Tokenizing, sub-string matching, and text validation
│   └── Commands/           # Modularized command processing engine
│       ├── CmdAuthenticate.cpp # Authentication, registration handshake, CAP negotiation, and command dispatch
│       ├── CmdChannel.cpp      # JOIN and KICK command handling with channel membership management
│       ├── CmdMessage.cpp      # PING command handling and PONG response generation
│       ├── CmdPrivmsg.cpp      # PRIVMSG and WHOIS command handling for users and channels
│       ├── CmdMode.cpp         # Channel MODE command parsing and mode flag management
│       └── CmdTopic.cpp        # TOPIC command handling and channel topic broadcasting
└── bot/
    ├── Makefile
    ├── include/            # Class definitions and headers for Bot part
    │   ├── Bot.hpp         # IRC bot networking, authentication, and automated command replies
    │   ├── IRCMessage.hpp  # Parsed IRC message fields for protocol command processing
    │   └── BotUtils.hpp    # Helper declarations for parsing raw IRC messages
    │
    └── src/                # Bot Source Code
        ├── main.cpp        # Bot startup, argument parsing, and server connection entry point
        ├── Bot.cpp         # IRC bot connection, message processing, and automated command responses
        └── BotUtils.cpp    # IRC message parsing implementation for bot communication
```
---

## Team Contributions

This project was built collaboratively, with the development duties divided into distinct operational branches:

- **Core Infrastructure (noaziki)**: Responsible for the core server architecture, bot implementation, client authentication, and handling the IRC connection lifecycle, including registration commands (`PASS`, `NICK`, `USER`), capability negotiation (`CAP`), and connection maintenance (`PING`/`PONG`).

- **Channel Management (aessaber)**: Designed the state machine for channel interaction and structured command logic for users joining and exiting rooms, including `JOIN`, `INVITE`, `KICK`, and `QUIT` operations.

- **Communication and Modes (melkess)**: Implemented client-to-client messaging protocols, topic controls, channel configuration layers, and standard Direct Client-to-Client (DCC) file transfers via `PRIVMSG`, `MODE`, `TOPIC`, and File Transfer protocols.

---

## Features

### Mandatory Part
Our implementation includes all standard IRC requirements to support a fully interactive chat environment:

*   **Capabilities and Handshake Negotiation:** Implements the IRC capability negotiation framework to improve compatibility with modern IRC clients. The server supports capability discovery (`CAP LS`), enabled capability listing (`CAP LIST`), capability requests and acknowledgements (`CAP REQ`, `CAP ACK`, `CAP NAK`), capability removal (`CAP CLEAR`), and negotiation completion (`CAP END`). The infrastructure also includes support for server-side capability updates through `CAP NEW` and `CAP DEL`.

    *   Currently advertised capability:
        *   `multi-prefix`: Supported through the CAP negotiation layer.

    *   **Implementation Note:** The server currently exposes only the operator channel prefix (`@`). Therefore, `multi-prefix` does not change the visible user prefix output yet, as no additional prefix levels (such as voice or half-operator modes) are implemented.
*   **Active Connection Verification:** Handles `PING` commands to respond with standard `PONG` payloads, maintaining clean connections and detecting half-open or hung client connections.
*   **Connection and User Registration:** Handles the standard client handshake sequence via `PASS` (server password verification), `NICK` (setting a unique nickname), and `USER` (specifying username and realname details) to establish a valid session.
*   **Channel Operations:**
    *   `JOIN` channels and automatically distribute messages to all active channel members.
    *   `PRIVMSG` for private messaging between individual users or to channels.
*   **Operator Privilege Commands:**
    *   `KICK` - Eject a client from a channel.
    *   `INVITE` - Invite a client to an invite-only channel.
    *   `TOPIC` - View or modify the channel's topic.
    *   `MODE` - Manage channel modes and permissions:
        *   `i`: Toggle Invite-only mode.
        *   `t`: Restrict `TOPIC` editing to operators.
        *   `k`: Configure/remove a channel key (password).
        *   `o`: Promote or demote channel operators.
        *   `l`: Impose a limit on the maximum number of users in a channel.

### Bonus Part
*   **File Transfer:** Supports direct client-to-client file sharing through standard DCC protocols.
*   **Interactive Bot:** An automated companion bot integrated into the server that responds to user queries, provides server status information, and offers utility commands.

---

## Instructions

### Compilation
The project comes with a robust, relink-proof Makefile that compiles the source code under the C++ 98 standard.

To compile the server, run:
```bash
make
```
This produces the `ircserv` executable using the flags `-Wall -Wextra -Werror -std=c++98`.

To clean up object files or recompile from scratch:
```bash
make clean    # Removes object files
make fclean   # Removes object files and the executable
make re       # Forces a complete re-compilation
```

### Execution
Run the executable with a designated port and connection password:

```bash
./ircserv <port> <password>
```
*   **port**: The port number the server listens on for incoming connections (e.g., 2175).
*   **password**: The password clients must provide to successfully authenticate.

Example:
```bash
./ircserv 2175 secret_password
```

### Connecting with a Client
You can test the server using tools such as `nc` or an IRC client like `KVIrc`.

#### Testing Packet Aggregation (with netcat)
To verify that the server correctly reconstructs partial commands sent over a low-bandwidth or fragmented stream, run:
```bash
nc -C 127.0.0.1 2175
```
Then send this commands:
```text
PASS secret_password
NICK guest
USER guest 0 * :realname
```

---

## Technical Architecture

*   **Single-Threaded Multiplexing:** To comply with subject restrictions, the server runs strictly on a single thread without utilizing fork(). 
*   **Non-Blocking I/O:** File descriptors for both the listening socket and connected clients are configured as non-blocking (O_NONBLOCK) via fcntl(). 
*   **Event Handling:** A central multiplexing loop powered by poll() manages socket readiness (reading, writing, and handling disconnection events) efficiently without wasting CPU cycles.
*   **Buffer Reconstruction:** The server maintains input buffers for each connected socket to cleanly aggregate partial packets and split incoming command chains on \r\n boundaries.

---

## Resources and AI Disclosure

### Academic and Technical References
* **RFC 1459 / RFC 2812:** The official specifications of the Internet Relay Chat (IRC) protocol.
* **Modern IRC Client Protocol Documentation (modern.ircdocs.horse):** A modern reference for IRC protocol behavior, numeric replies, capability negotiation, and client/server interoperability.
* **Beej's Guide to Network Programming:** A cornerstone tutorial on Unix sockets, TCP/IP networking, and multiplexing APIs.
* **Modern C++ Reference (cppreference.com):** Comprehensive reference for C++98 language features, the Standard Library, containers, memory management, and stream formatting.

### AI Usage Disclosure
In accordance with the pedagogical guidelines of the 42 Network, Artificial Intelligence was utilized strictly as a conceptual, architectural, and educational assistant. No code was generated or directly copied into this repository. AI support was limited to:
- **Protocol Verification**: Clarifying behavioral details of the IRC RFC 1459 and RFC 2812 protocols, particularly command sequences, expected numeric replies, and registration flows.
- **Architectural Guidance**: Discussing structural strategies for non-blocking file descriptor management and buffering data packets during a multiplexed `poll()` event loop.
- **Documentation Formatting**: Assisting in structuring and styling this technical `README.md` file to clearly organize compilation guides, contribution details, and architecture overviews. 