#include "../../include/Commands.hpp"
#include "../../include/Server.hpp"

void pingCommand(Server& server, Client* client, const Message& msg)
{
	if (msg.trailing.empty())
		return ;

	server.sendToClient(client,
		"PONG :" + msg.trailing + "\r\n");
}