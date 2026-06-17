#ifndef CHANNEL_HPP
#define CHANNEL_HPP

# include <string>
# include <map>
# include <set>
# include "Client.hpp"

class Server;

class	Channel
{
	private:
		std::string						name;// how users find and join the channel JOIN #name
		std::string						topic; // The current channel description/message.
		std::string						key; // A password required to join the channel.
		size_t							userLimit; // Max users in the channel.
		bool							inviteOnly; // If true → only invited users can join. (You cannot enter unless someone invites you)
		bool							topicProtected; // Controls whether only operators can change the topic.
		std::map<std::string, Client*>	members; // All users currently inside the channel.
		std::map<std::string, Client*>	operators; // Users with special permissions inside the channel.
		std::set<int>					invited; // users that can be members in InviteOnly channel.
		time_t							creationTime; // channel creation time
    public:
		Channel(){};
		~Channel(){};
		// Amino's mess
		Channel(const std::string& _name) : name(_name)
			{
				inviteOnly = false;
				topicProtected = true;
				userLimit = 0;
				creationTime = time(NULL);
			}
		const std::map<std::string, Client*>&	getMembers() const;
		const std::string	getInfos(const std::string& nick);
		const std::string	getModes();
		void	setinviteOnly(const bool enable);
		void	setTopicProtected(const bool enable);
		void	setTopic(const std::string &topic);
		const std::string	getTopic();
		bool	isTopicProtected();
		void	setKey(const std::string &key, const bool enable);
		void	addOperator(Client &client, const std::string &nick, const bool enable);
		void	setLimit(const size_t &limit);
		size_t	getUserLimit();
		const std::string	getName();
		bool	isMember(const std::string& nick) const;
		bool	isOperator(const std::string& nickname) ;

		void	broadcast(Server &server, const std::string& message, Client &client);
};

#endif