#include "../../include/Utils.hpp"
#include "../../include/Client.hpp"
#include "../../include/Server.hpp"
#include <map>

void	topicCommand(Server &server, Client &client, const Message &msg)
{
	const std::string	nick = client.getNickname();
	const int			fd_client = client.getFd();

	if (!client.isRegistered())
	{
		server.sendToClient(&client, ":ircserv 451 " + (nick.empty() ? "*" : nick) + " :You have not registered\r\n");
		return;
	}

	if (msg.args.empty())
	{
		server.sendToClient(&client, ":ircserv 461 " + nick + " TOPIC :Not enough parameters\r\n");
		return;
	}

	const std::string	channel_name = msg.args[0];

	if (channel_name.empty() || (channel_name[0] != '#' && channel_name[0] != '&'))
	{
		server.sendToClient(&client, ":ircserv 403 " + nick + " " + channel_name + " :No such channel\r\n");
		return;
	}

	Channel *channel = server.getChannel(channel_name);
	if (!channel)
	{
		server.sendToClient(&client, ":ircserv 403 " + nick + " " + channel_name + " :No such channel\r\n");
		return;
	}

	if (!channel->isMember(fd_client))
	{
		server.sendToClient(&client, ":ircserv 442 " + nick + " " + channel_name + " :You're not on that channel\r\n");
		return;
	}

	if (!msg.hasTrailing && msg.args.size() == 1)
	{
		if (channel->getTopic().empty())
			server.sendToClient(&client, ":ircserv 331 " + nick + " " + channel_name + " :No topic is set\r\n");
		else
		{
			server.sendToClient(&client, ":ircserv 332 " + nick + " " + channel_name + " :" + channel->getTopic() + "\r\n");
			server.sendToClient(&client, ":ircserv 333 " + nick + " " + channel_name + " "
				+ channel->getTopicSetter() + " " + channel->getTopicTime() + "\r\n");
		}
		return;
	}

	if (channel->isTopicProtected() && !channel->isOperator(fd_client))
	{
		server.sendToClient(&client, ":ircserv 482 " + nick + " " + channel_name + " :You're not channel operator\r\n");
		return;
	}

	channel->setTopic(msg.trailing);
	channel->setTopicSetter(nick + "!" + client.getUsername() + "@" + client.getHostname());
	channel->setTopicTime(std::time(NULL));

	server.broadcastToChannel(
		*channel,
		":" + nick + "!" + client.getUsername() + "@" + client.getHostname()
		+ " TOPIC " + channel_name
		+ " :" + msg.trailing + "\r\n"
	);
}

void	Server::broadcastToChannel(Channel& channel, const std::string& message)
{
	const std::map<int, Client*>& members = channel.getMembers();
	std::map<int, Client*>::const_iterator it = members.begin();

	for (; it != members.end(); ++it)
	{
		Client*	client = it->second;
		sendToClient(client, message);
	}
}