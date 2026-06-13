#ifndef UTILS_HPP
# define UTILS_HPP

# include <iostream>
# include <vector>
# include <sstream>
# include "Client.hpp"

struct Message
{
    std::string command;
    std::vector<std::string>    args;
    std::string trailing;
};

Message parseMessage(const std::string& line);

#endif