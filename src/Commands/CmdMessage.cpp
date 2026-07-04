#include "../../include/Commands.hpp"
#include "../../include/Server.hpp"

void pingCommand(Server& server, Client* client, const Message& msg)
{
	if (!client->isAuthenticated())
	{
		server.sendToClient(client, ":ircserv 451 " +
			(client->getNickname().empty() ? "*" : client->getNickname())
			+ " :You have not registered\r\n");
		return ;
	}

	std::string token;
	if (!msg.trailing.empty())
		token = msg.trailing;
	else if (!msg.args.empty())
		token = msg.args[0];
	else
		return ;

	server.sendToClient(client, "PONG :" + token + "\r\n");
}