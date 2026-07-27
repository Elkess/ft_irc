#include "../../include/Commands.hpp"
#include "../../include/Server.hpp"

void pingCommand(Server& server, Client* client, const Message& msg)
{
	if (msg.trailing.empty() && msg.args.empty())
	{
		std::string nick;

		if (client->getNickname().empty())
    		nick = "*";
		else
    		nick = client->getNickname();
		server.sendToClient(client,
			":ircserv 461 " + nick + " PING :Not enough parameters\r\n");
		return ;
	}

	std::string token;

	if (!msg.trailing.empty())
		token = msg.trailing;
	else
		token = msg.args[0];

	server.sendToClient(client,
		":ircserv PONG ircserv :" + token + "\r\n");
}