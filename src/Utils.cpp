#include "../include/Utils.hpp"

std::string	toLowerCase(const std::string s)
{
	const size_t	len = s.length();
	std::string		lower_s;

	for (size_t i = 0; i < len; i++)
		lower_s += std::tolower(s[i]);

	return (lower_s);
}

Client*	findClientByNick(const std::map<int, Client>& clients, const std::string& nick)
{
	for (std::map<int, Client>::const_iterator it = clients.begin();
		it != clients.end(); ++it)
	{
		if (toLowerCase(it->second.getNickname()) == toLowerCase(nick))
			return (const_cast<Client*>(&it->second));
	}
	return (NULL);
}

Message parseMessage(const std::string& line)
{
	Message msg;

	size_t pos = line.find(' ');

	if (pos == std::string::npos)
	{
		msg.command = line;
		return (msg);
	}

	msg.command = line.substr(0, pos);

	while (pos < line.size() && line[pos] == ' ')
		pos++;

	size_t start = pos;

	pos = line.find(':', start);

	std::stringstream ss(line.substr(start, pos - start));
	std::string token;

	while (std::getline(ss, token, ' '))
	{
		if (!token.empty())
			msg.args.push_back(token);
	}

	msg.hasTrailing = false;
	if (pos != std::string::npos)
	{
		msg.trailing = line.substr(pos + 1);
		msg.hasTrailing = true;
	}

	return (msg);
}

std::vector<std::string> splitString(const std::string& str, char delimiter) {
	std::vector<std::string> tokens;
	std::stringstream ss(str);
	std::string token;

	while (std::getline(ss, token, delimiter)) {
		if (!token.empty())
			tokens.push_back(token);
	}
		
	return (tokens);
}