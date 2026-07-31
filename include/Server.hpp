#ifndef SERVER_HPP
#define SERVER_HPP

/* ************************************************************************** */
/*                                Includes                                    */
/* ************************************************************************** */

#include <string>
#include <vector>
#include <map>
#include <exception>
#include <iostream>

#include <poll.h>
#include <csignal>
#include <cstring>

#include <unistd.h>
#include <fcntl.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#include "Client.hpp"
#include "Channel.hpp"
#include "Utils.hpp"
#include "Commands.hpp"

/* ************************************************************************** */
/*                                 Server                                     */
/* ************************************************************************** */


class Server
{
	private:

		int								socketFd;
		int								port;
		std::string						password;
		static bool						signalReceived;
		std::vector<pollfd>				pollfds;
		std::map<int, Client*>			clients;
		std::map<std::string, Channel*>	channels;
		std::vector<std::string> 		supportedCaps;

	public:

		// Construction
		Server();
		Server(int port, const std::string& password);
		~Server();

		// Server Lifecycle
		void	initServer();
		void	runServer();

		// Socket Configuration
		void	configureSocket();
		void	bindSocket();
		void	listenSocket();

		// Client Management
		void	acceptNewClient();
		void	removeClient(int fd);
		void	broadcastNickChange(Client* client, const std::string& oldNick,
                         const std::string& newNick);

		// Communication
		void	receiveData(int fd);
		void	sendToClient(Client* client, const std::string& msg);

		// Channel Management
		Channel*	addChannel(const std::string& name);
		Channel*	getChannel(const std::string& name);
		void		broadcastToChannel(Channel& channel,
						const std::string& message);

		// Message Handling
		void	handlePrivmsg(Client& client, const Message& msg);
		void	handleChannelPrivmsg(Client& client,
						const std::string& target,
						const std::string& message);
		void	handleUserPrivmsg(Client& client,
						const std::string& target,
						const std::string& message);

		// Utility Functions
		bool	nicknameExists(const std::string& nick);
		bool	hasSupportedCapability(const std::string& cap) const;
		bool	addSupportedCapability(const std::string& cap);
		bool	removeSupportedCapability(const std::string& cap);
		void	advertiseCapNew(const std::vector<std::string>& caps);
		void	advertiseCapDel(const std::vector<std::string>& caps);

		// Getters
		const std::string&					getPassword() const;
		std::map<int, Client*>&				getClients();
		std::map<std::string, Channel*>&	getChannels();
		const std::vector<std::string>&		getSupportedCaps() const;

		// Signal Handling
		static void	signalHandler(int signum);
};

#endif