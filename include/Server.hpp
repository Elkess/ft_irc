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
# include "Bot.hpp"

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
		Bot	bot;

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
    void	  receiveData(int fd);
		void    sendToClient(Client* client, const std::string& msg);


		// Getters
		const std::string&	getPassword() const;
    std::map<int, Client*>&	getClients();
    Bot&	getBot();

		// Amino's mess
    std::map<std::string, Channel*>& getChannels(); // DON'T PUSH

		// Amino's mess
		Channel*	getChannel(const std::string &name); // DON'T PUSH
		Channel*	addChannel(const std::string &name); // DON'T PUSH
		void		handlePrivmsg(Client &client, const Message &msg);
		void		handleChannelPrivmsg(Client &client, const std::string& ltarget, const std::string& message);
		void		handleUserPrivmsg(Client &client, const std::string& ltarget, const std::string& message);
		void		broadcastToChannel(Channel& channel, const std::string& message);

		// Helpers
		Client*	findClientByNick(const std::string& nick);
		bool	nicknameExists(const std::string& nick);
		
		// Signals
		static void	signalHandler(int signum);
};

#endif