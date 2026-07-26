#ifndef BOT_HPP
# define BOT_HPP

# include <ctime>
# include <string>
# include <sstream>
# include <cstdlib>
# include <cstring>
# include <unistd.h>
# include <iostream>
# include <algorithm>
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

		std::time_t _startTime;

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

		std::string	generateReply(const std::string& msg, std::string prefix);

		std::string getHelp() const;
		std::string getTime() const;
		std::string getDate() const;
		std::string getUptime() const;
		std::string getWhoami(std::string prefix) const;
		std::string getJoke() const;
		std::string getQuote() const;
		std::string getFortune() const;
		std::string getRandomItem(std::vector<std::string>& items,
									size_t& index) const;
};

#endif