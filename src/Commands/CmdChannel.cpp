#include "../../include/Commands.hpp"
#include "../../include/Server.hpp"
#include "../../include/Channel.hpp"

void joinCommand(Server& server, Client * client, const Message& msg)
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
		targetChannel->addOperator(* client, client->getNickname(), true);
		targetChannel->addMember(client);
	} else {
		// Add user to existing channel (Invite/Key checks will go here later!)
		targetChannel = it->second;
		targetChannel->addMember(client);
	}

	// 5. The Welcome Sequence & Broadcast
		
	// Construct the prefix: :nickname!username@hostname
	std::string prefix = ":" + client->getNickname() + "!" + client->getUsername() + "@" + client->getHostname();
	std::string joinMsg = prefix + " JOIN :" + channelName + "\r\n";

	// Broadcast the raw JOIN to everyone in the channel, including the new user.
	targetChannel->broadcastMessage(joinMsg);

	// RPL_TOPIC (332): Send only if the channel actually has a topic set.
	if (!targetChannel->getTopic().empty()) {
		server.sendToClient(client, "332 " + client->getNickname() + " " + channelName + " :" + targetChannel->getTopic() + "\r\n");
	}

	// RPL_NAMREPLY (353): List all users in the channel.
	// Note: The "=" indicates it is a public channel.
	std::string namesReply = "353 " + client->getNickname() + " = " + channelName + " :";
		
	std::map<int, Client*> members = targetChannel->getMembers();
	for (std::map<int, Client*>::iterator memIt = members.begin(); memIt != members.end(); ++memIt) {
		// Prefix operators with '@'.
		if (targetChannel->isOperator(memIt->first)) {
			namesReply += "@";
		}
		namesReply += memIt->second->getNickname() + " ";
	}
	namesReply += "\r\n";
	server.sendToClient(client, namesReply);

	// RPL_ENDOFNAMES (366): Signal the end of the name list.
	server.sendToClient(client, "366 " + client->getNickname() + " " + channelName + " :End of /NAMES list\r\n");
}