#ifndef CLIENT_HPP
#define CLIENT_HPP

# include <string>
# include <sys/socket.h>

class Client
{
	private:
		int			fd;
		std::string	nickname; // maximum length of nine (9) characters | protocol grammar rules
		std::string	username; // USER command.
		std::string	hostname; 
		std::string	realname;
		std::string	buffer; // Temporary storage for incoming data. Like TCP
		bool		authenticated;// {PASS}
		bool		registered; // Indicates whether the user completed IRC registration.{PASS, NICK, USER}
		/*
			Auth : security gate
			Registration : dentity completion step
		*/
		bool		isOperator;// if true client will have special privileges.

	public:
		Client();
		Client(int _fd);
		~Client();

};



#endif