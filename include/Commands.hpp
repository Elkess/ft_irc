#ifndef COMMANDS_HPP
# define COMMANDS_HPP

# include "Client.hpp"
# include "Utils.hpp"

class Server;

void    executeCommand(Server& server, Client* client, const Message& msg);
void    passCommand(Server& server, Client* client, const Message& msg);
void    nickCommand(Server& server, Client* client, const Message& msg);
void    userCommand(Server& server, Client* client, const Message& msg);

// Mode funcs
void	modeCommand(Server &server, Client& client, const Message& msg);
bool	validateModeCommand(Client& client,
						Channel& channel,
						const Message& msg);
void	applyMode(Channel& channel,
				char sign,
				char mode,
				const std::string& param);
                void	modeI(Channel& channel, bool enable);
void	modeT(Channel& channel, bool enable);
void	modeK(Channel& channel, bool enable, const std::string& key);
void	modeO(Channel& channel, bool enable, const std::string& nick);
void	modeL(Channel& channel, bool enable, const std::string& limit);

#endif