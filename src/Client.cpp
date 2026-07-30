#include "../include/Client.hpp"

Client::Client()
	: fd(-1),
	  nickname(""), username(""),
	  hostname(""), realname(""),
	  buffer(""), authenticated(false),
	  registered(false),
	  capNegotiating(false),
	  capVersion(0)
{}

Client::Client(int _fd)
	: fd(_fd),
	  nickname(""), username(""),
	  hostname(""), realname(""),
	  buffer(""), authenticated(false),
	  registered(false),
	  capNegotiating(false),
	  capVersion(0)
{}

Client::~Client()
{}

int Client::getFd() const
{
	return (fd);
}

const std::string& Client::getNickname() const
{
	return (nickname);
}

const std::string& Client::getUsername() const
{
	return (username);
}

const std::string& Client::getHostname() const
{
	return (hostname);
}

const std::string& Client::getRealname() const
{
	return (realname);
}

const std::string& Client::getBuffer() const
{
	return (buffer);
}

std::string& Client::getBuffer()
{
	return (buffer);
}

bool Client::isAuthenticated() const
{
	return (authenticated);
}

bool Client::isRegistered() const
{
	return (registered);
}

void Client::setNickname(const std::string& nick)
{
	nickname = nick;
}

void Client::setUsername(const std::string& user)
{
	username = user;
}

void Client::setHostname(const std::string& host)
{
	hostname = host;
}

void Client::setRealname(const std::string& real)
{
	realname = real;
}

void Client::setAuthenticated(bool value)
{
	authenticated = value;
}

void Client::setRegistered(bool value)
{
	registered = value;
}

void Client::setCapNegotiating(bool value)
{
	capNegotiating = value;
}

void Client::setCapVersion(unsigned int version)
{
	capVersion = version;
}

bool Client::addCapability(const std::string& cap)
{
	return (capabilities.insert(cap).second);
}

bool Client::removeCapability(const std::string& cap)
{
	return (capabilities.erase(cap) > 0);
}

void Client::clearCapabilities()
{
	capabilities.clear();
}

void Client::appendBuffer(const std::string& data)
{
	buffer += data;
}

void Client::clearBuffer()
{
	buffer.clear();
}

bool Client::canRegister() const
{
	return (authenticated &&
		!nickname.empty() &&
		!username.empty());
}

bool Client::isValidNickname(const std::string& nick) const
{
	if (nick.empty() || nick.length() > 9)
		return (false);

	std::string special = "[]\\`^{}_";

	if (!std::isalpha(static_cast<unsigned char>(nick[0]))
		&& special.find(nick[0]) == std::string::npos)
		return (false);

	for (size_t i = 1; i < nick.length(); i++)
	{
		char c = nick[i];

		if (!std::isalnum(static_cast<unsigned char>(c)) && c != '-'
			&& special.find(c) == std::string::npos)
			return (false);
	}

	return (true);
}

bool Client::isCapNegotiating() const
{
	return (capNegotiating);
}

bool Client::hasCapability(const std::string& cap) const
{
	return (capabilities.find(cap) != capabilities.end());
}

unsigned int Client::getCapVersion() const
{
	return (capVersion);
}

std::vector<std::string> Client::getCapabilities() const
{
	return (std::vector<std::string>(capabilities.begin(), capabilities.end()));
}

void Client::setPasswordAttempt(const std::string& pass)
{
	passwordAttempt = pass;
}

const std::string& Client::getPasswordAttempt() const
{
	return passwordAttempt;
}

void Client::setIpAddress(const std::string& ip)
{
	ipAddress = ip;
}

const std::string& Client::getIpAddress() const
{
	return (ipAddress);
}
