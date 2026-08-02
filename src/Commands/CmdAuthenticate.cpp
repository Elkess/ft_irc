#include "../../include/Server.hpp"

static void sendMotd(Server& server, Client *client)
{
	std::ifstream file("motd.txt");

	if (!file.is_open())
	{
		server.sendToClient(client,
			":ircserv 422 " + client->getNickname() +
			" :MOTD File is missing\r\n");
		return ;
	}

	server.sendToClient(client,
		":ircserv 375 " + client->getNickname() +
		" :- ircserv Message of the Day -\r\n");

	std::string line;
	while (std::getline(file, line))
	{
		server.sendToClient(client,
			":ircserv 372 " + client->getNickname() +
			" :- " + line + "\r\n");
	}

	server.sendToClient(client,
		":ircserv 376 " + client->getNickname() +
		" :End of /MOTD command.\r\n");
}

static void tryRegister(Server& server, Client* client)
{
	if (!client->isRegistered()
		&& !client->isCapNegotiating()
		&& !client->getPasswordAttempt().empty()
		&& !client->getNickname().empty()
		&& !client->getUsername().empty())
	{
		if (client->getPasswordAttempt() != server.getPassword())
		{
			server.sendToClient(client, ":ircserv 464 " + 
			(client->getNickname().empty() ? "*" : client->getNickname()) +
			" :Password incorrect\r\n");
			return ;
		}

		client->setAuthenticated(true);
		client->setRegistered(true);

		const std::string& nick = client->getNickname();

		server.sendToClient(client, ":ircserv 001 " + nick +
			" :Welcome to the IRC Network " + nick + 
			"!" + client->getUsername() + "@" +
			client->getIpAddress() + "\r\n");

		server.sendToClient(client, ":ircserv 002 " + nick +
			" :Your host is ircserv, running version 1.0\r\n");

		server.sendToClient(client, ":ircserv 003 " + nick +
			" :This server was created today\r\n");

		server.sendToClient(client, ":ircserv 004 " + nick +
			" ircserv 1.0 o itkol\r\n");

		server.sendToClient(client, ":ircserv 005 " + nick +
			" CHANTYPES=#& PREFIX=(o)@ CASEMAPPING=ascii " +
			"NICKLEN=9 CHANNELLEN=50 TOPICLEN=307 :are supported" +
			" by this server\r\n");

		sendMotd(server, client);
	}
}

static std::string joinCaps(const std::vector<std::string>& caps)
{
	std::string joined;

	for (size_t i = 0; i < caps.size(); ++i)
	{
		if (i != 0)
			joined += " ";
		joined += caps[i];
	}
	return (joined);
}

static void sendCapReply(Server& server, Client* client,
	const std::string& subcommand, const std::vector<std::string>& caps,
	bool allowMultiline)
{
	if (caps.empty())
	{
		server.sendToClient(client, ":ircserv CAP * " + subcommand + " :\r\n");
		return ;
	}

	if (!allowMultiline)
	{
		server.sendToClient(client, ":ircserv CAP * " + subcommand + " :" +
			joinCaps(caps) + "\r\n");
		return ;
	}

	std::vector<std::string> lines;
	std::string current;
	for (size_t i = 0; i < caps.size(); ++i)
	{
		const std::string token = caps[i];
		const std::string candidate = current.empty() ? token : current + " " + token;
		if (candidate.size() > 350 && !current.empty())
		{
			lines.push_back(current);
			current = token;
		}
		else
			current = candidate;
	}
	if (!current.empty())
		lines.push_back(current);

	for (size_t i = 0; i < lines.size(); ++i)
	{
		const bool hasMore = (i + 1 < lines.size());
		if (hasMore)
			server.sendToClient(client, ":ircserv CAP * " + subcommand +
				" * :" + lines[i] + "\r\n");
		else
			server.sendToClient(client, ":ircserv CAP * " + subcommand +
				" :" + lines[i] + "\r\n");
	}
}

static void sendInvalidCapSubcommand(Server& server, Client* client,
	const std::string& subcommand)
{
	const std::string nick = client->getNickname().empty() ? "*" : client->getNickname();
	server.sendToClient(client, ":ircserv 410 " + nick + " " + subcommand +
		" :Invalid CAP subcommand\r\n");
}

static unsigned int parseCapVersion(const Message& msg)
{
	std::string value;

	if (msg.args.size() > 1)
		value = msg.args[1];
	else if (msg.hasTrailing)
		value = msg.trailing;
	if (value.empty())
		return (0);
	for (size_t i = 0; i < value.size(); ++i)
	{
		if (!std::isdigit(static_cast<unsigned char>(value[i])))
			return (0);
	}
	std::istringstream iss(value);
	unsigned int parsed = 0;
	iss >> parsed;
	return (parsed);
}

static std::vector<std::string> parseCapTokens(const Message& msg, size_t startArg)
{
	std::string raw;

	if (msg.hasTrailing)
		raw = msg.trailing;
	else
	{
		for (size_t i = startArg; i < msg.args.size(); ++i)
		{
			if (!raw.empty())
				raw += " ";
			raw += msg.args[i];
		}
	}

	std::vector<std::string> tokens;
	std::stringstream ss(raw);
	std::string token;
	while (std::getline(ss, token, ' '))
	{
		if (!token.empty())
			tokens.push_back(token);
	}
	return (tokens);
}

void capCommand(Server& server, Client* client, const Message& msg)
{
	std::string subcommand;

	if (client->isRegistered())
	{
		server.sendToClient(client,
			":ircserv 462 " + client->getNickname()
			+ " :You may not reregister\r\n");
		return ;
	}

	if (!msg.args.empty())
	{
		subcommand = msg.args[0];
		for (size_t i = 0; i < subcommand.size(); ++i)
			subcommand[i] = std::toupper(static_cast<unsigned char>(subcommand[i]));
	}

	if (msg.args.empty() || subcommand == "LS")
	{
		client->setCapNegotiating(true);
		const unsigned int requestedVersion = parseCapVersion(msg);
		if (requestedVersion > client->getCapVersion())
			client->setCapVersion(requestedVersion);
		sendCapReply(server, client, "LS", server.getSupportedCaps(),
			client->getCapVersion() >= 302);
		return ;
	}

	if (subcommand == "LIST")
	{
		sendCapReply(server, client, "LIST", client->getCapabilities(),
			client->getCapVersion() >= 302);
		return ;
	}

	if (subcommand == "REQ")
	{
		std::vector<std::string> tokens = parseCapTokens(msg, 1);
		if (tokens.empty())
		{
			server.sendToClient(client, ":ircserv 461 CAP REQ :Not enough parameters\r\n");
			return ;
		}

		std::vector<std::string> toEnable;
		std::vector<std::string> toDisable;
		for (size_t i = 0; i < tokens.size(); ++i)
		{
			const std::string& token = tokens[i];
			bool disable = (token[0] == '-');
			std::string cap = disable ? token.substr(1) : token;
			if (cap.empty() || !server.hasSupportedCapability(cap))
			{
				sendCapReply(server, client, "NAK", tokens,
					client->getCapVersion() >= 302);
				return ;
			}
			if (disable)
				toDisable.push_back(cap);
			else
				toEnable.push_back(cap);
		}

		for (size_t i = 0; i < toEnable.size(); ++i)
			client->addCapability(toEnable[i]);
		for (size_t i = 0; i < toDisable.size(); ++i)
			client->removeCapability(toDisable[i]);

		sendCapReply(server, client, "ACK", tokens,
			client->getCapVersion() >= 302);
		return ;
	}

	if (subcommand == "CLEAR")
	{
		std::vector<std::string> enabled = client->getCapabilities();
		std::vector<std::string> removed;
		for (size_t i = 0; i < enabled.size(); ++i)
			removed.push_back("-" + enabled[i]);
		client->clearCapabilities();
		sendCapReply(server, client, "ACK", removed,
			client->getCapVersion() >= 302);
		return ;
	}

	if (subcommand == "END")
	{
		client->setCapNegotiating(false);
		tryRegister(server, client);
		return ;
	}

	if (subcommand == "ACK" || subcommand == "NAK"
		|| subcommand == "NEW" || subcommand == "DEL")
	{
		sendInvalidCapSubcommand(server, client, subcommand);
		return ;
	}

	sendInvalidCapSubcommand(server, client, subcommand);
}

void passCommand(Server& server, Client* client, const Message& msg)
{
	if (client->isRegistered())
	{
		server.sendToClient(client,
			":ircserv 462 :You may not reregister\r\n");
		return ;
	}

	std::string password;

	if (msg.hasTrailing)
	{
		if (!msg.args.empty() || msg.trailing.empty())
		{
			server.sendToClient(client,
				":ircserv 461 PASS :Not enough parameters\r\n");
			return ;
		}

		password = msg.trailing;
	}
	else
	{
		if (msg.args.size() != 1)
		{
			server.sendToClient(client,
				":ircserv 461 PASS :Not enough parameters\r\n");
			return ;
		}

		password = msg.args[0];
	}

	client->setPasswordAttempt(password);

	tryRegister(server, client);
}

void nickCommand(Server& server, Client* client, const Message& msg)
{
	if (msg.hasTrailing)
	{
		server.sendToClient(client,
			":ircserv 432 :" + msg.trailing + " :Erroneous nickname\r\n");
		return ;
	}

	if (msg.args.empty())
	{
		server.sendToClient(client,
				":ircserv 431 :No nickname given\r\n");
		return ;
	}

	if (msg.args.size() > 1)
	{
		server.sendToClient(client,
				":ircserv 432 " + msg.args[0] + " :Erroneous nickname\r\n");
		return ;
	}

	const std::string& nick = msg.args[0];

	if (!client->isValidNickname(nick))
	{
		server.sendToClient(client, ":ircserv 432 " + nick + " :Erroneous nickname\r\n");
		return ;
	}

	if (nick == client->getNickname())
		return ;

	if (server.nicknameExists(nick))
	{
		server.sendToClient(client, ":ircserv 433 * " + nick + " :Nickname is already in use\r\n");
		return ;
	}

	const std::string oldNick = client->getNickname();
	client->setNickname(nick);
	std::cout << "[NICK] " << (oldNick.empty() ? "(none)" : oldNick) << " -> " << nick << "\n";

	if (client->isRegistered())
		server.broadcastNickChange(client, oldNick, nick);

	tryRegister(server, client);
}

void userCommand(Server& server, Client* client, const Message& msg)
{
	if (client->isRegistered())
	{
		server.sendToClient(client, ":ircserv 462 :You may not reregister\r\n");
		return ;
	}

	std::string realname;

	if (msg.hasTrailing)
	{
		if (msg.args.size() != 3 || msg.trailing.empty())
		{
			server.sendToClient(client,
				":ircserv 461 USER :Not enough parameters\r\n");
			return ;
		}

		realname = msg.trailing;
	}
	else
	{
		if (msg.args.size() != 4)
		{
			server.sendToClient(client,
				":ircserv 461 USER :Not enough parameters\r\n");
			return ;
		}

		realname = msg.args[3];
	}

	client->setUsername(msg.args[0]);
	client->setHostname(msg.args[1]);
	client->setRealname(realname);

	std::cout << "[USER] set — username: " << client->getUsername()
			  << " realname: " << client->getRealname() << "\n";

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

	if (cmd == "PASS")
	{
		passCommand(server, client, msg);
		return ;
	}

	if (cmd == "NICK")
	{
		nickCommand(server, client, msg);
		return ;
	}

	if (cmd == "USER")
	{
		userCommand(server, client, msg);
		return ;
	}

	if (cmd == "PING")
	{
		pingCommand(server, client, msg);
		return ;
	}

	if (cmd == "PONG")
		return ;

	if (!client->isRegistered())
	{
		server.sendToClient(client, ":ircserv 451 " +
			(client->getNickname().empty() ? "*" : client->getNickname())
			+ " :You have not registered\r\n");
		return ;
	}

	else if (cmd == "JOIN")
		joinCommand(server, client, msg);
	else if (cmd == "INVITE")
		inviteCommand(server, client, msg);
	else if (cmd == "KICK")
		kickCommand(server, client, msg);
	else if (cmd == "QUIT")
		 quitCommand(server, client, msg);
	else if (cmd == "WHOIS")
		whoisCommand(server,  client, msg);
	else if (cmd == "MODE")
		modeCommand(server, *client, msg);
	else if (cmd == "TOPIC")
		topicCommand(server, *client, msg);
	else if (cmd == "PRIVMSG")
		server.handlePrivmsg(*client, msg);
	
	else
		server.sendToClient(client, ":ircserv 421 " + cmd + " :Unknown command\r\n");
}
