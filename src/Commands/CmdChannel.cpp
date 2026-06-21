#include "../../include/Commands.hpp"
#include "../../include/Server.hpp"
#include "../../include/Channel.hpp"

void joinCommand(Server & server, Client * client, const Message& msg)
{
	if (!client->isRegistered()) {
		server.sendToClient(client, "451 :You have not registered\r\n");
		return;
	}
	if (msg.args.empty()) {
		server.sendToClient(client, "461 " + client->getNickname() + " JOIN :Not enough parameters\r\n");
		return;
	}
	std::string channelName = msg.args[0];

	if (channelName.empty() || (channelName[0] != '#' && channelName[0] != '&')) {
		server.sendToClient(client, "403 " + client->getNickname() + " " + channelName + " :No such channel\r\n");
		return;
	}

	std::map<std::string, Channel*>& channels = server.getChannels();
	std::map<std::string, Channel*>::iterator it = channels.find(channelName);
	Channel* targetChannel;

	if (it == channels.end()) {
		targetChannel = new Channel(channelName); 
		channels[channelName] = targetChannel;
		targetChannel->addMember(client);
		targetChannel->addOperator(client->getFd());
	} else {
		targetChannel = it->second;
		// Future additions: Invite/Key/Limit checks go here before adding
		targetChannel->addMember(client);
	}

	std::string prefix = ":" + client->getNickname() + "!" + client->getUsername() + "@" + client->getHostname();
	std::string joinMsg = prefix + " JOIN :" + channelName + "\r\n";

	server.broadcastToChannel(*targetChannel, joinMsg);

	if (!targetChannel->getTopic().empty()) {
		server.sendToClient(client, ":ircserv 332 " + client->getNickname() + " " + channelName + " :" + targetChannel->getTopic() + "\r\n");
	}

	std::string namesReply = ":ircserv 353 " + client->getNickname() + " = " + channelName + " :";
		
	std::map<int, Client*> members = targetChannel->getMembers();
	for (std::map<int, Client*>::iterator memIt = members.begin(); memIt != members.end(); ++memIt) {
		if (targetChannel->isOperator(memIt->first)) {
			namesReply += "@";
		}
		namesReply += memIt->second->getNickname() + " ";
	}
	namesReply += "\r\n";
	server.sendToClient(client, namesReply);
	server.sendToClient(client, ":ircserv 366 " + client->getNickname() + " " + channelName + " :End of /NAMES list\r\n");
}