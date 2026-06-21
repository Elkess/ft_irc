#ifndef BOTUTILS_HPP
# define BOTUTILS_HPP

# include <string>
# include "IRCMessage.hpp"

IRCMessage parseIRCMessage(const std::string& line);

#endif