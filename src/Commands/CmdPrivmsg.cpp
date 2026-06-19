#include "../../include/Server.hpp"
#include "../../include/Client.hpp"

std::string	toLowerCase(const std::string s)
{
	const size_t	len = s.length();
	std::string		lower_s = "";

	for (size_t i = 0; i < len; i++)
		lower_s += std::tolower(s[i]);

	return (lower_s);
}

void	Server::handlePrivmsg(Client &client, const Message &msg)
 {
	const std::vector<std::string>	args = msg.args;
	const std::string				message = msg.trailing;

	if (!client.isRegistered())
	{
		this->sendToClient(&client, ":ircserv 451 :You have not registered");
		return ;
	}

	if (args.empty() || args[0].empty())
	{
		this->sendToClient(&client, ":ircserv 411 :No recipient given PRIVMSG");
		return ;
	}

	if (message.empty())
	{
		this->sendToClient(&client, ":ircserv 412 :No text to send");
		return ;
	}

	const std::string	targets = args[0];
	std::stringstream	ss(targets);
	std::string			target;

	while (std::getline(ss, target, ','))
	{
		if (target.empty())
			continue ;

		const std::string	lower_target = toLowerCase(target);

		if (lower_target[0] == '#' || lower_target[0] == '&')
			handleChannelPrivmsg(client, lower_target, message);
		else
			handleUserPrivmsg(client, lower_target, message);
	}
}

void	Server::handleChannelPrivmsg(Client &sender, const std::string &target, const std::string &message)
{
	std::map<std::string, Channel*>::iterator it = this->channels.find(target);

	if (it == this->channels.end())
	{
		this->sendToClient(&sender, "403 " + target + " :No such channel");
		return ;
	}

	Channel	*channel = it->second;
	if (!channel->isMember(sender.getNickname()))
	{
		this->sendToClient(&sender, "404 " + target + " :Cannot send to channel");
		return ;
	}

	const std::string	privmsg = ":" + sender.getNickname() + "!" + sender.getUsername();
								+ "@" + sender.getHostname() + " PRIVMSG " + target + ":"
								+ message + "\r\n";

	channel->broadcast(*this, message, sender);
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

	Client	*target_client = findClientByNick(target);

	if (!target_client)
	{
		this->sendToClient(&sender, "401 " + target + " :No such nick/channel");
		return ;
	}

	std::string	formattedMsg = ":" + sender.getNickname() + "!" + sender.getUsername() 
								+ "@" + sender.getHostname() + " PRIVMSG " + target_client->getNickname() 
								+ " :" + message + "\r\n";

	this->sendToClient(target_client, message);
}
