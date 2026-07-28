#ifndef UTILS_HPP
# define UTILS_HPP

# include <iostream>
# include <vector>
# include <sstream>
# include "Client.hpp"
#include <string>
#include <vector>
#include <map>

struct Message
{
	std::string					command;
	std::vector<std::string>	args;
	std::string					trailing;
};

Message						parseMessage(const std::string& line);
Client*						findClientByNick(const std::map<int, Client*> &clients, const std::string& nick);
std::vector<std::string>	splitString(const std::string& str, char delimiter);

#endif