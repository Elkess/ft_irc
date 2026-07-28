#ifndef BOT_HPP
# define BOT_HPP

# include <string>
# include <sstream>
# include <unistd.h>
# include <iostream>
# include <arpa/inet.h>
# include <sys/socket.h>
# include <netinet/in.h>
# include "BotUtils.hpp"

class Bot
{
	private:

		int			_socketFd;

		std::string	_serverIp;
		int			_port;
		std::string	_password;

		std::string	_nickname;
		std::string	_username;

		std::string	_buffer;

	public:

		Bot(const std::string& ip, int port,
			const std::string& password);

		~Bot();

		void	connectToServer();
		void	authenticate();
		void	run();

	private:

		void	handleLine(const std::string& line);
		void	handleMessage(const IRCMessage& msg);

		void	handlePing(const IRCMessage& msg);
		void	handlePrivmsg(const IRCMessage& msg);

		void	sendRaw(const std::string& msg);

		std::string	generateReply(const std::string& msg);

		std::string getTime() const;
		std::string getDate() const;
		std::string getHelp() const;
		std::string getJoke() const;
		std::string getQuote() const;
		std::string getFortune() const;
		std::string getStatus() const;
		std::string getDefinition() const;	
};

#endif