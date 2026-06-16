#include "../../include/Commands.hpp"
#include "../../include/Server.hpp"

static void tryRegister(Server& server, Client* client)
{
	if (!client->isRegistered() && client->canRegister())
	{
		client->setRegistered(true);

		std::string nick = client->getNickname();

		server.sendToClient(client, ":ircserv 001 " + nick +
			" :Welcome to the IRC Network\r\n");

		server.sendToClient(client, ":ircserv 002 " + nick +
			" :Your host is ircserv\r\n");

		server.sendToClient(client, ":ircserv 003 " + nick +
			" :This server was created today\r\n");

		server.sendToClient(client, ":ircserv 004 " + nick +
			" ircserv 1.0 o o\r\n");

		std::cout << "Client registered: " << nick << "\n";
	}
}

void capCommand(Server& server, Client* client, const Message& msg)
{
	if (!msg.args.empty() && msg.args[0] == "LS")
		server.sendToClient(client, ":ircserv CAP * LS :\r\n");

	else if (!msg.args.empty() && msg.args[0] == "REQ")
	{
		server.sendToClient(client, ":ircserv CAP * NAK :" +
			msg.trailing + "\r\n");
	}
	else if (!msg.args.empty() && msg.args[0] == "END")
	{
		(void)server;
		(void)client;
	}
}

void passCommand(Server& server, Client* client, const Message& msg)
{
	if (msg.args.empty())
	{
		server.sendToClient(client,
			":ircserv 461 PASS :Not enough parameters\r\n");
		return ;
	}

	if (client->isRegistered())
	{
		server.sendToClient(client,
		":ircserv 462 :You may not reregister\r\n");
		return ;
	}

	if (client->isAuthenticated())
		return ;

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
		return ;
	}

	if (!client->isAuthenticated())
	{
		server.sendToClient(client,
			":ircserv 451 :You have not registered\r\n");
		return ;
	}

	if (!client->isValidNickname(msg.args[0]))
	{
		server.sendToClient(client,
			":ircserv 432 " + msg.args[0] +
			" :Erroneous nickname\r\n");
		return ;
	}

	std::string newNick = msg.args[0];

	if (newNick == client->getNickname())
		return ;

	if (server.nicknameExists(newNick))
	{
		server.sendToClient(client,
		":ircserv 433 " + newNick +
		" :Nickname is already in use\r\n");
		return ;
	}

	std::string oldNick = client->getNickname();
	client->setNickname(newNick);
	std::cout << "[NICK] " << (oldNick.empty() ? "(none)" : oldNick)
			  << " -> " << newNick << std::endl;

	if (client->isRegistered())
	{
		server.sendToClient(client,
			":" + oldNick + " NICK :" + newNick + "\r\n");
	}

	tryRegister(server, client);
}

void userCommand(Server& server, Client* client, const Message& msg)
{
	if (msg.args.size() < 3 || msg.trailing.empty())
	{
		server.sendToClient(client,
		":ircserv 461 USER :Not enough parameters\r\n");
		return ;
	}

	if (!client->isAuthenticated())
	{
		server.sendToClient(client,
			":ircserv 451 :You have not registered\r\n");
		return ;
	}

	if (client->isRegistered())
	{
		server.sendToClient(client,
		":ircserv 462 :You may not reregister\r\n");
		return ;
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
	std::string cmd = msg.command;

	for (size_t i = 0; i < cmd.size(); i++)
		cmd[i] = std::toupper(static_cast<unsigned char>(cmd[i]));

	if (cmd == "CAP")
	{
		capCommand(server, client, msg);
		return ;
	}

	// Nouha's section
	if (cmd == "PASS")
		passCommand(server, client, msg);
	else if (cmd == "NICK")
		nickCommand(server, client, msg);
	else if (cmd == "USER")
		userCommand(server, client, msg);
	else if (cmd == "PING")
		pingCommand(server, client, msg);

	else if (!client->isRegistered())
	{
		server.sendToClient(client,
			":ircserv 451 :You have not registered\r\n");
		return ;
	}

	// Aboda's section
	// else if (cmd == "JOIN")
	// 	 joinCommand(/*parameters*/);
	// else if (cmd == "INVITE")
	// 	 inviteCommand(/*parameters*/);
	// else if (cmd == "KICK")
	// 	 kickCommand(/*parameters*/);
	// else if (cmd == "QUIT")
	// 	 quitCommand(/*parameters*/);
	// Amona's section
	// else if (cmd == "MODE")
	// 	 modeCommand(/*parameters*/);
	// else if (cmd == "TOPIC")
	// 	 topicCommand(/*parameters*/);
	// else if (cmd == "PRIVMSG")
	// 	 privmsgCommand(/*parameters*/);
	else
	{
	    server.sendToClient(client,":ircserv 421 " +
			cmd + " :Unknown command\r\n");
	}
}
