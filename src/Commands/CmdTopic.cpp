#include "../../include/Utils.hpp"
#include "../../include/Client.hpp"
#include "../../include/Server.hpp"

void	topicCommand(Server &server, Client &client, const Message &msg)
{
	const std::string	&nick = client.getNickname();

	if (!client.isRegistered())
	{
		server.sendToClient(&client, "ircserv 451 " + (nick.empty() ? "*" : nick) + " :You have not registered");
		return;
	}

	if (msg.args.size() == 0)
	{
		server.sendToClient(&client, "ircserv 461 " + nick + " TOPIC :Not enough parameters");
		return;
	}

	const std::string channel_name = msg.args[0];

	if (channel_name.empty() || (channel_name[0] != '#' && channel_name[0] != '&'))
	{
		server.sendToClient(&client, "ircserv 403 " + nick + " " + channel_name + " :No such channel");
		return;
	}

	Channel *channel = server.getChannel(channel_name);
	if (!channel)
	{
		server.sendToClient(&client, "ircserv 403 " + nick + " " + channel_name + " :No such channel");
		return;
	}

	if (!channel->isMember(nick))
	{
		server.sendToClient(&client, "ircserv 442 " + nick + " " + channel_name + " :You're not on that channel");
		return;
	}

	if (msg.trailing.empty() && msg.args.size() == 1)
	{
		if (channel->getTopic().empty())
			server.sendToClient(&client, "ircserv 331 " + nick + " " + channel_name + " :No topic is set");
		else
			server.sendToClient(&client, "ircserv 332 " + nick + " " + channel_name + " :" + channel->getTopic());
		return;
	}

	if (channel->isTopicProtected() && !channel->isOperator(nick))
	{
		server.sendToClient(&client, "ircserv 482 " + nick + " " + channel_name + " :You're not channel operator");
		return;
	}

	channel->setTopic(msg.trailing);

	server.broadcastToChannel(
		*channel,
		":" + client.getNickname() + "!" + client.getUsername() + client.getHostname()
		+" TOPIC " + channel_name +
		" :" + msg.trailing
	);
}

void	Server::broadcastToChannel(Channel& channel, const std::string& message)
{
	const std::map<std::string, Client*>& members = channel.getMembers();
	std::map<std::string, Client*>::const_iterator it = members.begin();

	for (; it != members.end(); ++it)
	{
		Client*	client = it->second;
		if (!client)
			continue;

		sendToClient(client, message);
	}
}