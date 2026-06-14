#include "../../include/Commands.hpp"
#include "../../include/Channel.hpp"
#include "../include/Server.hpp"

Channel*	Server::getChannel(const std::string name) {
	std::map<std::string, Channel*>::iterator it = channels.find(name);

	if (it != channels.end())
		return (it->second);
	return (NULL);
}

void	modeCommand(Server &server, Client& client, const Message& msg) {

	if ( !msg.args.size() )
	{
		std::cerr << "461_ERR_NEEDMOREPARAMS" << std::endl;
		return ;
	}

	std::string	channelName = msg.args[0];

	if ( channelName[0] != '#' && channelName[0] != '&' )
	{
		std::cerr << "403_ERR_NOSUCHCHANNEL (bad prefix)" << std::endl;
		return ;
	}
	
	Channel*	channel = server.getChannel(channelName);
	if (!channel)
	{
		std::cerr << "403_ERR_NOSUCHCHANNEL (bad prefix)" << std::endl;
		return ;
	}

	if (msg.args.size() == 1)
	{
		const std::string	modes = channel->getInfos(client.getNickname());
		std::cout << modes;
		return ;
	}
	const std::string	modesString = msg.args[1];
	for (size_t i = 0; i < modesString.length(); i++)
	{
		char	c = modesString[i];
		if ( c == '+' || c == '-')
			continue;
	}
}

bool	validateModeCommand(Client& client,
						Channel& channel,
						const Message& msg) {

						}

void	applyMode(Channel& channel,
				char sign,
				char mode,
				const std::string& param) {
/*
	switch(mode):

	case 'i':
		modeI(channel, sign == '+')
		break

	case 't':
		modeT(channel, sign == '+')
		break

	case 'k':
		modeK(channel, sign == '+', param)
		break

	case 'o':
		modeO(channel, sign == '+', param)
		break

	case 'l':
		modeL(channel, sign == '+', param)
		break

	default:
		ignore or error
*/
				}

void	modeI(Channel& channel, bool enable) {
/*
	if enable == true:
		channel.inviteOnly = true
	else:
		channel.inviteOnly = false
*/
}
void	modeT(Channel& channel, bool enable) {
/*
	if enable:
		channel.topicRestricted = true
	else:
		channel.topicRestricted = false
*/
}
void	modeK(Channel& channel, bool enable, const std::string& key) {
/*
	if enable:
		if key is empty → error (must have key)
		channel.key = key
		channel.hasKey = true

	else:
		channel.key = ""
		channel.hasKey = false
*/
}
void	modeO(Channel& channel, bool enable, const std::string& nick) {
/*
	find client inside channel by nick

	if not found → ERR_USERNOTINCHANNEL

	if enable:
		add to operators set
	else:
		remove from operators set
*/
}
void	modeL(Channel& channel, bool enable, const std::string& limit) {
/*
	if enable:
		convert limit to int
		if invalid → ignore or error
		channel.userLimit = limit
		channel.hasLimit = true

	else:
		channel.hasLimit = false
		channel.userLimit = 0
*/
}

