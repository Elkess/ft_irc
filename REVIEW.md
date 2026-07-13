# Code Review

I reviewed the current codebase without changing any source files. The main issues I found are below.

## Findings

1. The project does not build cleanly in its current state. In [src/main.cpp](src/main.cpp#L29), `std::time` is used but the proper time header is not included, and `make` stops with a compile error before reaching the rest of the project.

2. Server startup failure is reported as success. In [src/main.cpp](src/main.cpp#L41-L47), `server.initServer()` is wrapped in a `try/catch`, but the `catch` only prints the error and the program still returns `0`. That makes initialization failures look like successful exits.

3. `MODE` and `JOIN` do not use the same channel key format. [src/Commands/CmdChannel.cpp](src/Commands/CmdChannel.cpp#L34-L45) stores channels with the leading `#` or `&`, but [src/Commands/CmdMode.cpp](src/Commands/CmdMode.cpp#L36-L40) strips that prefix before looking the channel up. As a result, `MODE` can fail to find channels that were just joined.

4. The `PRIVMSG` channel target string is assembled incorrectly. In [src/Commands/CmdPrivmsg.cpp](src/Commands/CmdPrivmsg.cpp#L79-L83), the message construction is split across lines in a way that leaves the join expression malformed. This is likely to break the outgoing IRC prefix and should be treated as a real bug.

5. The `TOPIC` broadcast prefix is missing the `@` separator between username and hostname. In [src/Commands/CmdTopic.cpp](src/Commands/CmdTopic.cpp#L61-L66), the prefix is built as `nick!userhost` instead of `nick!user@host`, which produces a non-standard IRC prefix.

## Overall opinion

The structure is workable for a student IRC server, but there are a few protocol-level defects and at least one hard compile issue that need attention. The highest-priority fix is the build failure, followed by the channel lookup mismatch and the broken IRC message formatting.