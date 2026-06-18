#include "../include/Channel.hpp"
#include "../include/Server.hpp"
# include <iostream>
#include <sstream>

void	Channel::broadcast(Server &server, const std::string& message, Client &client)
{
	std::map<std::string, Client*>::iterator it = this->members.begin();
	for (; it != this->members.end(); it++)
	{
		const int	fd = it->second->getFd();
		if ( fd == client.getFd() )
			continue ;

		server.sendToClient(&client, message);
	}
}

void	Channel::setTopic(const std::string &topic) {
	this->topic = topic;
}

const std::string	Channel::getTopic(){
	return (this->topic);
}

const std::map<std::string, Client*>&	Channel::getMembers() const
{
	return members;
}

size_t	Channel::getUserLimit() 
{
	return (this->userLimit);
}

const std::string	Channel::getName() {
	return (this->name);
}

bool	Channel::isTopicProtected() {
	return (this->topicProtected);
}


bool Channel::isOperator(const std::string& nickname) {
	std::map<std::string, Client*>::iterator it = operators.find(nickname);
	
	if (it != operators.end())
		return true;
	return false;
}

const std::string Channel::getModes()
{
	std::string	modes = "+";

	if (this->inviteOnly)
		modes += 'i';
	if (this->topicProtected)
		modes += 't';
	if (!this->key.empty())
		modes += 'k';
	if (this->userLimit > 0)
		modes += "l";
	return modes;
}

const std::string	Channel::getInfos(const std::string &nick)
{
	std::ostringstream	oss;

	oss << ":ircserv 324 "
		<< nick << " "
		<< this->name << " "
		<< getModes() << "\r\n";

	oss << ":ircserv 329 "
		<< nick << " "
		<< this->name << " "
		<< this->creationTime << "\r\n";

	return (oss.str());
}

void	Channel::setinviteOnly(const bool enable) {
	this->inviteOnly = enable;
}

void	Channel::setTopicProtected(const bool enable) {
	this->topicProtected = enable;
}

void	Channel::setKey(const std::string &key, const bool enable) {
	if (enable)
		this->key = key;
	else
		this->key.clear();
}

bool Channel::isMember(const std::string& nick) const
{
	return (members.find(nick) != members.end());
}

void	Channel::addOperator(Client &client, const std::string &nick, bool enable) {
	if (enable)
		this->operators[nick] = this->members[nick];
	else
		this->operators.erase(nick);
		client.setOperatorStatus(enable);
}

void	Channel::setLimit(const size_t &limit) {
	this->userLimit = limit;
}
