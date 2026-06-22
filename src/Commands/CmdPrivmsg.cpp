#include "../../include/Server.hpp"
#include "../../include/Client.hpp"
#include <map>

std::string	toLowerCase(const std::string s)
{
	const size_t	len = s.length();
	std::string		lower_s = "";

	for (size_t i = 0; i < len; i++)
		lower_s += std::tolower(s[i]);

	return (lower_s);
}

void Server::handlePrivmsg(Client &client, const Message &msg)
{
	const std::vector<std::string>	args = msg.args;
	std::string						client_nick = client.getNickname();
	
	if (client_nick.empty()) client_nick = "*";

	if (!client.isRegistered())
	{
		this->sendToClient(&client, ":ircserv 451 " + client_nick + " :You have not registered\r\n");
		return ;
	}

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

	// 4. Extract Targets and Loop (Comma-separated)
	const std::string   targets = args[0];
	std::stringstream   ss(targets);
	std::string         target;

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

	const std::string	privmsg = ":" + sender.getNickname() + "!" + sender.getUsername();
								+ "@" + sender.getHostname() + " PRIVMSG " + target + ":"
								+ message + "\r\n";

	channel->broadcast(*this, privmsg, sender);
}

void	Server::handleUserPrivmsg(Client &sender, const std::string& target, const std::string& message) {

  // Check if the target is the bot
	if (toLowerCase(target) == toLowerCase(bot.getName()))
	{
		std::string reply = bot.generateReply(message);
		std::string botMsg = ":" + bot.getName() + "!bot@ircserv PRIVMSG "
			+ sender.getNickname() + " :" + reply + "\r\n";
		sendToClient(&sender, botMsg);
		return ;
	}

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
