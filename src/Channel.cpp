#include "../include/Channel.hpp"
#include <sstream>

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
