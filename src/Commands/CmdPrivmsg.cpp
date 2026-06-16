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

void	Server::handlePrivmsg(int client_id, const std::vector<std::string>& s)
{
	if (!this->clients[client_id]->isRegistered())
	{
		this->sendToClient(this->clients[client_id], ":ircserv 451 :You have not registered");
		return ;
	}

	if (s.size() < 2 || s[1].empty())
	{
		this->sendToClient(this->clients[client_id], ":ircserv 412 :No text to send");
		return ;
	}

	const std::string	target =	s[0];
	const std::string	message = s[1];
	const std::string	lower_target = toLowerCase(target);

	if (lower_target[0] == '#' || lower_target[0] == '&')
		handleChannelPrivmsg(client_id, lower_target, message);
	else
		handleUserPrivmsg(client_id, lower_target, message);
}

void	Server::handleChannelPrivmsg(int client_id, const std::string &target, const std::string &message)
{
	std::map<std::string, Channel*>::iterator it = this->channels.find(target);

	Client *sender = this->clients[client_id];
	if (it == this->channels.end())
	{
		this->sendToClient(sender, "403 " + target + " :No such channel");
		return ;
	}

	Channel	*channel = it->second;
	if (channel->isMember(sender->getNickname()))
	{
		this->sendToClient(sender, "404 " + target + " :Cannot send to channel");
		return ;
	}

	const std::string	privmsg = ":" + sender->getNickname() + "!" + sender->getUsername();
								+ "@" + sender->getHostname() + " PRIVMSG " + target + ":"
								+ message + "\r\n";

	channel->broadcast(message, client_id);
}


