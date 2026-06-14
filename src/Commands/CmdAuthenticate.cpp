#include "../../include/Commands.hpp"
#include "../../include/Server.hpp"
#include <string>

static void tryRegister(Server& server, Client* client)
{
    if (!client->isRegistered() && client->canRegister())
    {
        client->setRegistered(true);

        server.sendToClient(client, ":ircserv 001 " +
            client->getNickname() + " :Welcome to the IRC Network\r\n");

        std::cout << "Client registered\n";
    }
}

void passCommand(Server& server, Client* client, const Message& msg)
{
    if (msg.args.empty())
    {
        server.sendToClient(
            client,
            ":ircserv 461 PASS :Not enough parameters\r\n"
        );
        return;
    }

    if (client->isAuthenticated())
        return;

    if (msg.args[0] == server.getPassword())
    {
        client->setAuthenticated(true);
        std::cout << "[PASS] OK\n";
    }
    else
    {
        server.sendToClient(client,
        ":ircserv 464 :Password incorrect\r\n");
    }

    tryRegister(server, client);
}

void nickCommand(Server& server, Client* client, const Message& msg)
{
    if (msg.args.empty())
    {
        server.sendToClient(client,
            ":ircserv 431 :No nickname given\r\n");
        return;
    }

    std::string nick = msg.args[0];

    for (std::map<int, Client*>::iterator it = server.getClients().begin();
         it != server.getClients().end(); ++it)
    {
        if (it->second && it->second->getNickname() == nick)
        {
            server.sendToClient(client, ":ircserv 433 " +
            nick + " :Nickname is already in use\r\n");
            return;
        }
    }

    client->setNickname(nick);
    std::cout << "[NICK] set to " << nick << std::endl;

    tryRegister(server, client);
}

void userCommand(Server& server, Client* client, const Message& msg)
{
    if (msg.args.size() < 3)
    {
        server.sendToClient(client,
        ":ircserv 461 USER :Not enough parameters\r\n");
        return;
    }

    client->setUsername(msg.args[0]);
    client->setHostname(msg.args[1]);
    client->setRealname(msg.trailing);

    std::cout << "[USER] set\n";
    std::cout << " username: " << client->getUsername() << std::endl;
    std::cout << " realname: " << client->getRealname() << std::endl;

    tryRegister(server, client);
}

void executeCommand(Server& server, Client* client, const Message& msg)
{
    const std::string   cmd = msg.command;
    // Nouha's section
    if (cmd == "PASS")
        passCommand(server, client, msg);
    else if (cmd == "NICK")
        nickCommand(server, client, msg);
    else if (cmd == "USER")
        userCommand(server, client, msg);
    // Aboda's section
    // else if (cmd == "JOIN")
    //     joinCommand(/*parameters*/);
    // else if (cmd == "INVITE")
    //     inviteCommand(/*parameters*/);
    // else if (cmd == "KICK")
    //     kickCommand(/*parameters*/);
    // else if (cmd == "QUIT")
    //     quitCommand(/*parameters*/);
    // // Amona's section
    // else if (cmd == "MODE")
    //     modeCommand(/*parameters*/);
    // else if (cmd == "TOPIC")
    //     topicCommand(/*parameters*/);
    // else if (cmd == "PRIVMSG")
    //     privmsgCommand(/*parameters*/);
    else
        std::cout << "[UNKNOWN] " << msg.command << std::endl;
    // ADD YOUR COMDS
}
