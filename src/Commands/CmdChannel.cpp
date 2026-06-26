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
		
	std::vector<std::string> channelList = splitString(msg.args[0], ',');
	std::vector<std::string> keyList;

	if (msg.args.size() > 1)
		keyList = splitString(msg.args[1], ',');

	for (size_t i = 0; i < channelList.size(); ++i) {
		std::string channelName = channelList[i];
		std::string providedKey = "";

		if (i < keyList.size())
			providedKey = keyList[i];

		if (channelName.empty() || (channelName[0] != '#' && channelName[0] != '&')) {
			server.sendToClient(client, "403 " + client->getNickname() + " " + channelName + " :No such channel\r\n");
			continue; 
		}

		std::map<std::string, Channel*>& channels = server.getChannels();
		std::map<std::string, Channel*>::iterator it = channels.find(channelName);
		Channel* targetChannel;

		if (it == channels.end()) {
			targetChannel = new Channel(channelName);

			if (!providedKey.empty())
				targetChannel->setKey(providedKey, true);

			channels[channelName] = targetChannel;
			targetChannel->addMember(client);
			targetChannel->addOperator(client->getFd());
		} else {
			targetChannel = it->second;
			if (!targetChannel->getKey().empty()) {
				if (providedKey != targetChannel->getKey()) {
					server.sendToClient(client, "475 " + client->getNickname() + " " + channelName + " :Cannot join channel (+k)\r\n");
					continue;
				}
			}
			targetChannel->addMember(client);
		}

		std::string prefix = ":" + client->getNickname() + "!" + client->getUsername() + "@" + client->getHostname();
		std::string joinMsg = prefix + " JOIN :" + channelName + "\r\n";

		server.broadcastToChannel(*targetChannel, joinMsg);

		if (!targetChannel->getTopic().empty()) {
			server.sendToClient(client, ":ircserv 332 " + client->getNickname() + " " + channelName + " :" + targetChannel->getTopic() + "\r\n");
		}

		std::string namesReply = ":ircserv 353 " + client->getNickname() + " = " + channelName + " :";
			
		const std::map<int, Client*>& members = targetChannel->getMembers();
		for (std::map<int, Client*>::const_iterator memIt = members.begin(); memIt != members.end(); ++memIt) {
			if (targetChannel->isOperator(memIt->first)) {
				namesReply += "@";
			}
			namesReply += memIt->second->getNickname() + " ";
		}
		namesReply += "\r\n";
		server.sendToClient(client, namesReply);
		server.sendToClient(client, ":ircserv 366 " + client->getNickname() + " " + channelName + " :End of /NAMES list\r\n");
	}
}