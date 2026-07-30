#ifndef COMMANDS_HPP
# define COMMANDS_HPP

# include <fstream>
# include <cstdlib>
# include "Client.hpp"
# include "Channel.hpp"
# include "Utils.hpp"

class Server;

void	executeCommand(Server& server, Client* client, const Message& msg);
void	passCommand(Server& server, Client* client, const Message& msg);
void	nickCommand(Server& server, Client* client, const Message& msg);
void	userCommand(Server& server, Client* client, const Message& msg);
void	pingCommand(Server& server, Client* client, const Message& msg);
void	capCommand(Server& server, Client* client, const Message& msg);  

// Mode funcs
void	modeCommand(Server &server, Client& client, const Message& msg);
void	topicCommand(Server &server, Client &client, const Message &message);
void    whoisCommand(Server& server, Client* client, const Message& msg);

// Channel Commands:
void	joinCommand(Server & server, Client * client, const Message& msg);
void	kickCommand(Server &server, Client *client, const Message& msg);
void	inviteCommand(Server & server, Client * client, const Message & msg);
void    quitCommand(Server &server, Client *client, const Message& msg);

bool	needsParam(char mode, char sign);

#endif