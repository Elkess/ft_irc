#include "../../include/Server.hpp"
#include "../../include/Client.hpp"
#include <map>

void Server::handlePrivmsg(Client &client, const Message &msg)
{
	const std::vector<std::string>	args = msg.args;
	std::string						client_nick = client.getNickname();

	if (args.empty() || args[0].empty())
	{
		this->sendToClient(&client, ":ircserv 411 " + client_nick + " :No recipient given (PRIVMSG)\r\n");
		return ;
	}

	std::string message = msg.trailing;
	if (message.empty() && args.size() > 1)
		message = args[1];

	if (message.empty())
	{
		this->sendToClient(&client, ":ircserv 412 " + client_nick + " :No text to send\r\n");
		return ;
	}

	const std::string	targets = args[0];
	std::stringstream	ss(targets);
	std::string			target;

	while (std::getline(ss, target, ','))
	{
		if (target.empty())
			continue ;

		if (target[0] == '#' || target[0] == '&')
			handleChannelPrivmsg(client, target, message);
		else
			handleUserPrivmsg(client, target, message);
	}
}

void	Server::handleChannelPrivmsg(Client &sender, const std::string &target, const std::string &message)
{
	std::map<std::string, Channel*>::iterator it = this->channels.find(target);

	if (it == this->channels.end())
	{
		this->sendToClient(&sender, "403 " + target + " :No such channel\r\n");
		return ;
	}

	Channel	*channel = it->second;
	if (!channel->isMember(sender.getFd()))
	{
		this->sendToClient(&sender, "404 " + target + " :Cannot send to channel\r\n");
		return ;
	}

	const std::string	privmsg = ":" + sender.getNickname() + "!" + sender.getUsername()
								+ "@" + sender.getHostname() + " PRIVMSG " + target + ":"
								+ message + "\r\n";

	channel->broadcast(*this, privmsg, sender);
}

void	Server::handleUserPrivmsg(Client &sender, const std::string& target, const std::string& message) {
	Client	*target_client = findClientByNick(this->clients, target);

	if (!target_client)
	{
		this->sendToClient(&sender, "401 " + target + " :No such nick/channel\r\n");
		return ;
	}

	std::string	privmsg = ":" + sender.getNickname() + "!" + sender.getUsername() 
								+ "@" + sender.getHostname() + " PRIVMSG " + target_client->getNickname() 
								+ " :" + message + "\r\n";
  
	this->sendToClient(target_client, privmsg);
}

void whoisCommand(Server& server, Client* client, const Message& msg) {
	if (msg.args.empty())
	{
		server.sendToClient(client, ":ircserv 431 " + client->getNickname() + " :No nickname given\r\n");
		return;
	}

	const std::string target_nick = msg.args[0];
	Client* target = findClientByNick(server.getClients(), target_nick);
	
	if (!target)
	{
		server.sendToClient(client, ":ircserv 401 " + client->getNickname() + " " + target_nick + " :No such nick/channel\r\n");
		return;
	}

	// DEBUG: Print what we're actually sending
	std::cout << "[WHOIS DEBUG] Sending hostname: '" << target->getHostname() << "'\n";
	std::cout << "[WHOIS DEBUG] Username: '" << target->getUsername() << "'\n";
	std::cout << "[WHOIS DEBUG] Realname: '" << target->getRealname() << "'\n";

	server.sendToClient(client, ":ircserv 311 " + client->getNickname() + " " + target->getNickname() + " " + target->getUsername() + " " + target->getHostname() + " * :" + target->getRealname() + "\r\n");
	server.sendToClient(client, ":ircserv 318 " + client->getNickname() + " " + target_nick + " :End of WHOIS list\r\n");
}
// void	whoisCommand(Server& server, Client* client, const Message& msg) {
// 	if (msg.args.empty())
// 	{
// 		server.sendToClient(client, ":ircserv 431 " + client->getNickname() + " :No nickname given\r\n");
// 		return;
// 	}

// 	const std::string target_nick = msg.args[0];

// 	Client	*target = findClientByNick(server.getClients(), target_nick);
// 	if (!target)
// 	{
// 		server.sendToClient(client, ":ircserv 401 " + client->getNickname() + " " + target_nick + " :No such nick/channel\r\n");
// 		return;
// 	}

// 	server.sendToClient(client, ":ircserv 311 " + client->getNickname() + " " + target->getNickname() + " " + target->getUsername() + " " + target->getHostname() + " * :" + target->getRealname() + "\r\n");
// 	server.sendToClient(client, ":ircserv 318 " + client->getNickname() + " " + target_nick + " :End of WHOIS list\r\n");
// }
