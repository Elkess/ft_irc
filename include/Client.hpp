#ifndef CLIENT_HPP
#define CLIENT_HPP

# include <string>
# include <cctype>
# include <vector>
# include <set>
# include <sys/socket.h>

class Client
{
	private:
		int							fd;
		std::string					nickname;
		std::string					username;
		std::string					hostname; 
		std::string					realname;
		std::string					buffer;
		bool						authenticated;
		bool						registered;
    	bool 						capNegotiating;
    	unsigned int				capVersion;
    	std::set<std::string>		capabilities;
		std::string					passwordAttempt;
		std::string					ipAddress;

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
		const std::string&	getPasswordAttempt() const;
		const std::string&	getIpAddress() const;


		// Setters
		void	setNickname(const std::string& nick);
		void	setUsername(const std::string& user);
		void	setHostname(const std::string& host);
		void	setRealname(const std::string& real);
		void	setAuthenticated(bool value);
		void	setRegistered(bool value);
		void	setCapNegotiating(bool value);
		void	setCapVersion(unsigned int version);
		void	setPasswordAttempt(const std::string& pass);
		void	setIpAddress(const std::string& ip);
		bool	addCapability(const std::string& cap);
		bool	removeCapability(const std::string& cap);
		void	clearCapabilities();

		void	appendBuffer(const std::string& data);
		void	clearBuffer();

		// Helpers
		bool	canRegister() const;
		bool	isRegistered() const;
		bool	isAuthenticated() const;
		bool 	isValidNickname(const std::string& nick) const;
		bool	isCapNegotiating() const;
		bool	hasCapability(const std::string& cap) const;
		unsigned int				getCapVersion() const;
		std::vector<std::string>	getCapabilities() const;
};



#endif