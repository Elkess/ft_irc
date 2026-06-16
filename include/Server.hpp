#ifndef SERVER_HPP
# define SERVER_HPP

# include <string>
# include <vector>
# include <poll.h>
# include <map>
# include <sys/socket.h>
# include <exception>
# include <fcntl.h>
# include <netinet/in.h>
# include <iostream>
# include <unistd.h>
# include <csignal>
# include "Client.hpp"
# include "Channel.hpp"
# include "Utils.hpp"
# include "Commands.hpp"

class Server
{
	private:
		int	socketFd;
		int	port;
		std::string	password;
		static bool signalReceived;
		std::vector<pollfd> pollfds;
		std::map<int, Client*> clients;
		std::map<std::string, Channel*> channels;

	public:
		Server();
		Server(int port, const std::string& password);
		~Server();

		// Server life
		void	initServer();
		void	runServer();

		// Socket setup
		void	configureSocket();
		void	bindSocket();
		void	listenSocket();

		// Client management
		void	acceptNewClient();
		void	removeClient(int _fd);
		
		// Communication
		void	receiveData(int fd);
		static void	signalHandler(int signum);
		void	sendToClient(Client* client, const std::string& msg);

		// Getters
		const std::string&	getPassword() const;
    	std::map<int, Client*>&	getClients();
    	std::map<std::string, Channel*>& getChannels(); // DON'T PUSH

		// helper funcs DON'T PUSH
		Channel*	getChannel(const std::string &name); // DON'T PUSH
		Channel*	addChannel(const std::string &name); // DON'T PUSH
};

#endif