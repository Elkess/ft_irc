#include "../../include/Commands.hpp"
#include "../../include/Server.hpp"
#include "../../include/Channel.hpp"
#include "../../include/Client.hpp"
#include <string>

void joinCommand(Server & server, Client * client, const Message & msg) {
	if (msg.args.empty()) {
		server.sendToClient(client, ":ircserv 461 " + client->getNickname() + " JOIN :Not enough parameters\r\n");
		return ;
		server.sendToClient(client, ":ircserv 461 " + client->getNickname() + " JOIN :Not enough parameters\r\n");
		return ;
	}
	if (msg.args[0] == "0") {
		std::map<std::string, Channel*> & allChannels = server.getChannels();
		std::map<std::string, Channel*>::iterator it = allChannels.begin();
		
		while (it != allChannels.end()) {
			Channel* currentChannel = it->second;
			const std::map<int, Client*>& members = currentChannel->getMembers();

			if (members.find(client->getFd()) != members.end()) {
				std::string prefix = ":" + client->getNickname() + "!" + client->getUsername() + "@" + client->getIpAddress();
				std::string partMsg = prefix + " PART :" + currentChannel->getName() + "\r\n";

				server.broadcastToChannel(*currentChannel, partMsg);
				currentChannel->removeMember(client->getFd(), server);

				if (currentChannel->getMembers().empty()) {
					delete currentChannel;
					allChannels.erase(it++);
					continue; 
				}
			}
			it++;
		}
		return ;
		return ;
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

		if (channelName.empty() || channelName.length() > 50 || (channelName[0] != '#' && channelName[0] != '&')) {
			server.sendToClient(client, ":ircserv 403 " + client->getNickname() + " " + channelName + " :No such channel\r\n");
			server.sendToClient(client, ":ircserv 403 " + client->getNickname() + " " + channelName + " :No such channel\r\n");
			continue; 
		}

		std::map<std::string, Channel*> & channels = server.getChannels();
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
			if (targetChannel->isMember(client->getFd())) {
        		continue;
    		}
			if (!targetChannel->getKey().empty()) {
				if (providedKey != targetChannel->getKey()) {
					server.sendToClient(client, ":ircserv 475 " + client->getNickname() + " " + channelName + " :Cannot join channel (+k)\r\n");
					server.sendToClient(client, ":ircserv 475 " + client->getNickname() + " " + channelName + " :Cannot join channel (+k)\r\n");
					continue;
				}
			}
			if (targetChannel->getUserLimit() > 0 && targetChannel->getMembers().size() >= targetChannel->getUserLimit()) {
				server.sendToClient(client, ":ircserv 471 " + client->getNickname() + " " + channelName + " :Cannot join channel (+l)\r\n");
				server.sendToClient(client, ":ircserv 471 " + client->getNickname() + " " + channelName + " :Cannot join channel (+l)\r\n");
				continue;
			}
			if (targetChannel->isInviteOnly() && !targetChannel->isInvited(client->getFd())) {
				server.sendToClient(client, ":ircserv 473 " + client->getNickname() + " " + channelName + " :Cannot join channel (+i)\r\n");
				server.sendToClient(client, ":ircserv 473 " + client->getNickname() + " " + channelName + " :Cannot join channel (+i)\r\n");
				continue;
			}
			targetChannel->addMember(client);
		}

		std::string prefix = ":" + client->getNickname() + "!" + client->getUsername() + "@" + client->getIpAddress();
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

void kickCommand(Server & server, Client * client, const Message & msg) {
	if (msg.args.size() < 2) {
		server.sendToClient(client, ":ircserv 461 " + client->getNickname() + " KICK :Not enough parameters\r\n");
		return ;
		server.sendToClient(client, ":ircserv 461 " + client->getNickname() + " KICK :Not enough parameters\r\n");
		return ;
	}

	std::string channelName = msg.args[0];
	std::string targetNick = msg.args[1];
	std::string reason = (msg.args.size() > 2) ? msg.args[2] : "Kicked by operator";

	Channel* channel = server.getChannel(channelName);

	if (!channel) {
		server.sendToClient(client, ":ircserv 403 " + client->getNickname() + " " + channelName + " :No such channel\r\n");
		return ;
		server.sendToClient(client, ":ircserv 403 " + client->getNickname() + " " + channelName + " :No such channel\r\n");
		return ;
	}

	if (!channel->isMember(client->getFd())) {
		server.sendToClient(client, ":ircserv 442 " + client->getNickname() + " " + channelName + " :You're not on that channel\r\n");
		return ;
		server.sendToClient(client, ":ircserv 442 " + client->getNickname() + " " + channelName + " :You're not on that channel\r\n");
		return ;
	}

	if (!channel->isOperator(client->getFd())) {
		server.sendToClient(client, ":ircserv 482 " + client->getNickname() + " " + channelName + " :You're not channel operator\r\n");
		return ;
		server.sendToClient(client, ":ircserv 482 " + client->getNickname() + " " + channelName + " :You're not channel operator\r\n");
		return ;
	}

	Client* targetClient = findClientByNick(server.getClients(), targetNick);
	if (!targetClient || !channel->isMember(targetClient->getFd())) {
		server.sendToClient(client, ":ircserv 441 " + client->getNickname() + " " + targetNick + " " + channelName + " :They aren't on that channel\r\n");
		return ;
		server.sendToClient(client, ":ircserv 441 " + client->getNickname() + " " + targetNick + " " + channelName + " :They aren't on that channel\r\n");
		return ;
	}

	std::string prefix = ":" + client->getNickname() + "!" + client->getUsername() + "@" + client->getIpAddress();
	std::string kickMsg = prefix + " KICK " + channelName + " " + targetNick + " :" + reason + "\r\n";
	server.broadcastToChannel(*channel, kickMsg);

	channel->removeMember(targetClient->getFd(), server);

	if (channel->getMembers().empty()) {
		server.getChannels().erase(channelName);
		delete channel;
	}
}

void	inviteCommand(Server & server, Client * client, const Message & msg) {
	if (msg.args.size() < 2) {
		server.sendToClient(client, ":ircserv 461 " + client->getNickname() + " INVITE :Not enough parameters\r\n");
		server.sendToClient(client, ":ircserv 461 " + client->getNickname() + " INVITE :Not enough parameters\r\n");
		return;
	}

	std::string targetNick = msg.args[0];
	std::string channelName = msg.args[1];
	Client* targetClient = findClientByNick(server.getClients(), targetNick);

	if (!targetClient) {
		server.sendToClient(client, ":ircserv 401 " + client->getNickname() + " " + targetNick + " :No such nick/channel\r\n");
		server.sendToClient(client, ":ircserv 401 " + client->getNickname() + " " + targetNick + " :No such nick/channel\r\n");
		return;
	}

	Channel * channel = server.getChannel(channelName);
	if (!channel) {
		server.sendToClient(client, ":ircserv 403 " + client->getNickname() + " " + channelName + " :No such channel\r\n");
		server.sendToClient(client, ":ircserv 403 " + client->getNickname() + " " + channelName + " :No such channel\r\n");
		return;
	}

	if (!channel->isMember(client->getFd())) {
		server.sendToClient(client, ":ircserv 442 " + client->getNickname() + " " + channelName + " :You're not on that channel\r\n");
		server.sendToClient(client, ":ircserv 442 " + client->getNickname() + " " + channelName + " :You're not on that channel\r\n");
		return;
	}

	if (channel->isMember(targetClient->getFd())) {
		server.sendToClient(client, ":ircserv 443 " + client->getNickname() + " " + targetNick + " " + channelName + " :is already on channel\r\n");
		server.sendToClient(client, ":ircserv 443 " + client->getNickname() + " " + targetNick + " " + channelName + " :is already on channel\r\n");
		return;
	}

	if (channel->isInviteOnly() && !channel->isOperator(client->getFd())) {
		server.sendToClient(client, ":ircserv 482 " + client->getNickname() + " " + channelName + " :You're not channel operator\r\n");
		server.sendToClient(client, ":ircserv 482 " + client->getNickname() + " " + channelName + " :You're not channel operator\r\n");
		return;
	}

	channel->addInvite(targetClient->getFd());

	server.sendToClient(client, ":ircserv 341 " + client->getNickname() + " " + targetNick + " " + channelName + "\r\n");
	server.sendToClient(client, ":ircserv 341 " + client->getNickname() + " " + targetNick + " " + channelName + "\r\n");

	std::string prefix = ":" + client->getNickname() + "!" + client->getUsername() + "@" + client->getIpAddress();
	std::string inviteMsg = prefix + " INVITE " + targetNick + " :" + channelName + "\r\n";
	server.sendToClient(targetClient, inviteMsg);
}

void quitCommand(Server &server, Client *client, const Message& msg)
{
	std::string reason = "Client Quit";
	if (!msg.args.empty()) {
		reason = msg.args[0];
	}

	std::string prefix = ":" + client->getNickname() + "!" + client->getUsername() + "@" + client->getIpAddress();
	std::string quitMsg = prefix + " QUIT :" + reason + "\r\n";

	std::map<std::string, Channel*>& allChannels = server.getChannels();
	std::map<std::string, Channel*>::iterator it = allChannels.begin();
	
	while (it != allChannels.end()) {
		Channel* currentChannel = it->second;

		if (currentChannel->isMember(client->getFd())) {
			server.broadcastToChannel(*currentChannel, quitMsg);
			currentChannel->removeMember(client->getFd(), server);

			if (currentChannel->getMembers().empty()) {
				delete currentChannel;
				allChannels.erase(it++);
				continue; 
			}
		}
		++it;
	}

	server.sendToClient(client, "ERROR :Closing Link (" + client->getNickname() + ")[QUIT: " + reason + "]\r\n");
	server.removeClient(client->getFd());
}