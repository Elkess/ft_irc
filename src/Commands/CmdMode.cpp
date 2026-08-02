#include "../../include/Commands.hpp"
#include "../../include/Channel.hpp"
#include "../../include/Server.hpp"

void	applyMode(Server &server, Client &client, Channel& channel, char sign, char mode, const std::string& param);

void	modeI(Channel& channel, const bool enable);
void	modeT(Channel& channel, const bool enable);
void	modeK(Server &server, Client &client, Channel& channel, const bool enable, const std::string& key);
void	modeO(Server &server, Client &client, Channel& channel, bool enable, const std::string& nick);
void	modeL(Server &server, Client &client, Channel& channel, const bool enable, const std::string& limit);

Channel*	Server:: getChannel(const std::string &name) {
	std::map<std::string, Channel>::iterator it = channels.find(toLowerCase(name));

	if ( it != channels.end() )
		return (&(it->second));
	return (NULL);
}

void	modeCommand(Server &server, Client& client, const Message& msg) {
	if ( !msg.args.size() )
	{
		server.sendToClient(&client, ":ircserv 461 " + client.getNickname() + " MODE :Not enough parameters\r\n");
		return ;
	}

	std::string channel_name = msg.args[0];

	if ( channel_name[0] != '#' && channel_name[0] != '&' )
	{
		server.sendToClient(&client, ":ircserv 476 " + client.getNickname() + " " + channel_name +  " :Bad Channel Mask\r\n");
		return ;
	}

	Channel* channel = server.getChannel(channel_name);
	if (!channel)
	{
		server.sendToClient(&client, ":ircserv 403 " + client.getNickname() + " " + channel_name + " :No such channel\r\n");
		return ;
	}

	if (msg.args.size() == 1)
	{
		const std::string   modes = channel->getInfos(client.getFd());
		server.sendToClient(&client, modes);
		return ;
	}

	if (!channel->isOperator(client.getFd()))
	{
		server.sendToClient(&client, ":ircserv 482 " + client.getNickname() + " " + channel_name + " :You're not channel operator\r\n");
		return ;
	}

	const std::string	modes_string = msg.args[1];
	if (modes_string[0] != '+' && modes_string[0] != '-')
	{
		server.sendToClient(&client, ":ircserv 461 " + client.getNickname() + " MODE :Not enough parameters\r\n");
		return ;
	}
	size_t				index = 0;
	char				sign = '+';
	const size_t		len = modes_string.length();
	for (size_t i = 0; i < len; i++)
	{
		char	m = modes_string[i];
		if (m == '+' || m == '-') {
			sign = m;
			continue ;
		}

		std::string	param;
		if (msg.args.size() > 2 + index)
			param = msg.args[2+index];
		applyMode(server, client, *channel, sign, m, param);
		if ( needsParam(m, sign) )
			index++;
	}
}

bool	needsParam(char mode, char sign) {
	if (mode == 'o')
		return (true); 
	if ((mode == 'l' && sign == '+') || (mode == 'k'  && sign == '+'))
		return (true);
	return (false);
}

void	applyMode(Server &server, Client &client, Channel& channel, char sign, char mode, const std::string& param)
{
	if (!channel.isOperator(client.getFd()))
	{
		server.sendToClient(&client, ":ircserv 482 " + client.getNickname() + " " + channel.getName() + " :You're not channel operator\r\n");
		return ;
	}
	switch (mode)
	{
		case 'i':
			modeI(channel, (sign == '+'));
			break;
		case 't':
			modeT(channel, (sign == '+'));
			break;
		case 'k':
			modeK(server, client, channel, (sign == '+'), param);
			break;
		case 'o':
			modeO(server, client, channel, (sign == '+'), param);
			break;
		case 'l':
			modeL(server, client, channel, (sign == '+'), param);
			break;
		default:
			server.sendToClient(&client, ":ircserv 472 " + client.getNickname() + " " + mode + " :is unknown mode char to me\r\n");
			break;
	}
}

void	modeI(Channel& channel, const bool enable) {
	channel.setinviteOnly(enable);
}

void	modeT(Channel& channel, bool enable) {
	channel.setTopicProtected(enable);
}

void	modeK(Server &server, Client &client, Channel& channel, bool enable, const std::string& key) {
	if (key.empty() && enable)
	{
		server.sendToClient(&client, ":ircserv 461 " + client.getNickname() + " MODE :Not enough parameters\r\n");
		return ;
	}

	channel.setKey(key, enable);
}

void	modeO(Server &server, Client &client, Channel& channel, bool enable, const std::string& nick) {
	Client*	target_client = findClientByNick(server.getClients(), nick);
	if (!target_client)
	{
		server.sendToClient(&client, ":ircserv 401 " + client.getNickname() + " " + nick + " :No such nick/channel\r\n");
		return ;
	}

	int	fd_target = target_client->getFd();
	if (!channel.isMember(fd_target))
	{
		server.sendToClient(&client, ":ircserv 441 " + client.getNickname() + " " + nick + " " + channel.getName() + " :They aren't on that channel\r\n");
		return ;
	}

	if (enable)
		channel.addOperator(fd_target);
	else
		channel.deleteOperator(fd_target);
}

void	modeL(Server &server, Client &client, Channel& channel, bool enable, const std::string& limit) {
	std::string	prefix = client.getNickname() + "!" + client.getUsername() + "@" + client.getIpAddress();

		if (!enable)
		{
			channel.setLimit(0);
			server.broadcastToChannel(channel,
				":" + prefix + " MODE " + channel.getName() + " -l\r\n");
			return ;
		}

		if (limit.empty())
		{
			server.sendToClient(&client, ":ircserv 461 " + client.getNickname() + " MODE :Not enough parameters\r\n");
			return ;
		}

		errno = 0;
		char*	end = NULL;
		long	limit_number = std::strtol(limit.c_str(), &end, 10);

		if (end == limit.c_str() || *end != '\0' || errno == ERANGE || limit_number < 0)
		{
			server.sendToClient(&client, ":ircserv 472 " + client.getNickname() + " l :Invalid mode parameter\r\n");
			return ;
		}
		channel.setLimit(limit_number);
		server.broadcastToChannel(channel,
			":" + prefix + " MODE " + channel.getName() + " +l " + limit + "\r\n");
}
