#ifndef CLIENT_HPP
#define CLIENT_HPP

# include <string>
# include <cctype>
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

		// Getters
		int		getFd() const;
		const std::string&	getNickname() const;
		const std::string&	getUsername() const;
		const std::string&	getHostname() const;
		const std::string&	getRealname() const;
		const std::string&	getBuffer() const;
		std::string&		getBuffer();

		// Setters
		void	setNickname(const std::string& nick);
		void	setUsername(const std::string& user);
		void	setHostname(const std::string& host);
		void	setRealname(const std::string& real);
		void	setRegistered(bool value);
		void	setAuthenticated(bool value);
		void	setOperatorStatus(bool value);

		void	appendBuffer(const std::string& data);
		void	clearBuffer();

		// Helpers
		bool	canRegister() const;
		bool	isRegistered() const;
		bool	isAuthenticated() const;
		bool	getOperatorStatus() const;
		bool 	isValidNickname(const std::string& nick) const;

};



#endif