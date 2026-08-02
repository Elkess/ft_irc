#include "../include/Channel.hpp"
#include "../include/Server.hpp"
#include <iostream>
#include <sstream>

const std::map<int, Client*>& Channel::getMembers() const {
	return members;
}

const std::string	Channel::getInfos(int fd) const {
	std::ostringstream	oss;
	std::string			nick;

	std::map<int, Client*>::const_iterator it = members.find(fd);
	if (it != members.end() && it->second) {
		nick = it->second->getNickname();
	}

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

const std::string Channel::getModes() const {
	std::string	modes = "+";

	if (this->inviteOnly)
		modes += 'i';
	if (this->topicProtected)
		modes += 't';
	if (!this->key.empty())
		modes += 'k';
	if (this->userLimit > 0)
		modes += "l";
	return (modes);
}

void	Channel::setTopic(const std::string &topic) {
	this->topic = topic;
	if (topic.empty())
	{
		this->topicSetter.clear();
		this->topicTime = 0;
	}
}

const std::string	Channel::getTopic() const {
	return (this->topic);
}

bool	Channel::isTopicProtected() const {
	return (this->topicProtected);
}

void	Channel::setKey(const std::string &key, const bool enable) {
	if (enable)
		this->key = key;
	else
		this->key.clear();
}

void	Channel::addOperator(int fd) {
	this->operators[fd] = this->members[fd];
}
void	Channel::deleteOperator(int fd) {
	this->operators.erase(fd);
}

void	Channel::setLimit(size_t limit) {
	this->userLimit = limit;
}

size_t	Channel::getUserLimit() const {
	return (this->userLimit);
}

const std::string	Channel::getName() const {
	return (this->name);
}

bool Channel::isMember(int fd) const {
	return (this->members.find(fd) != this->members.end());
}

bool Channel::isOperator(int fd) const {
	return (this->operators.find(fd) != this->operators.end());
}

void	Channel::broadcast(Server &server, const std::string& message, Client &client) {
	std::map<int, Client*>::iterator it = this->members.begin();
	for (; it != this->members.end(); it++)
	{
		const int	fd = it->second->getFd();
		if ( fd == client.getFd() )
			continue ;

		server.sendToClient(it->second, message);
	}
}

void	Channel::setTopicProtected(bool enable) {
	this->topicProtected = enable;
}

void	Channel::setinviteOnly(bool enable) {
	this->inviteOnly = enable;
}

void	Channel::setTopicSetter(const std::string &setter) {
	this->topicSetter = setter;
}

void	Channel::setTopicTime(time_t t) {
	this->topicTime = t;
}

const std::string&	Channel::getTopicSetter() const {
	return (this->topicSetter);
}

std::string	Channel::getTopicTime() const {
	std::stringstream ss;
	ss << this->topicTime;
	std::string str = ss.str();
	return (str);
}

const std::string &	Channel::getKey() const {
	return (this->key);
}

void	Channel::addMember(Client * client) {
	if (!client)
		return ;
	this->members[client->getFd()] = client;
}

bool	Channel::isInviteOnly() const {
	return (this->inviteOnly);
}

bool	Channel::isInvited(int fd) const {
	return (this->invited.find(fd) != this->invited.end());
}

void	Channel::removeMember(int fd, Server& server) {
	if (this->members.find(fd) != this->members.end()) {
		this->members.erase(fd);
	}
	if (this->operators.find(fd) != this->operators.end()) {
		this->operators.erase(fd);
	}
	if (this->invited.find(fd) != this->invited.end()) {
		this->invited.erase(fd);
	}
	if (!this->members.empty() && this->operators.empty()) {
		std::map<int, Client*>::iterator nextInLine = this->members.begin();
		this->addOperator(nextInLine->first);

		std::string modeMsg = ":ircserv MODE " + this->name + " +o " + nextInLine->second->getNickname() + "\r\n";
		server.broadcastToChannel(*this, modeMsg);
	}
}

void	Channel::addInvite(int fd) {
	this->invited.insert(fd);
}