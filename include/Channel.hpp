#ifndef CHANNEL_HPP
#define CHANNEL_HPP

# include <string>
# include <sstream>
# include <map>
# include <set>
# include "Client.hpp"

#define MAX_TOPIC_LENGTH 512

class Server;

class	Channel
{
	private:
		std::string				name;// how users find and join the channel JOIN #name
		std::string				topic; // The current channel description/message.
		std::string				key; // A password required to join the channel.
		size_t					userLimit; // Max users in the channel.
		bool					inviteOnly; // If true → only invited users can join. (You cannot enter unless someone invites you)
		bool					topicProtected; // Controls whether only operators can change the topic.
		std::map<int, Client*>	members; // All users currently inside the channel.
		std::map<int, Client*>	operators; // Users with special permissions inside the channel.
		std::set<int>			invited; // users that can be members in InviteOnly channel.
		time_t					creationTime; // channel creation time
		std::string				topicSetter; // nick!user@host of who set the topic
		time_t					topicTime; // when the topic was set

  public:
		Channel(){};
		~Channel(){};
		Channel(const std::string& _name) : name(_name)
		{
			inviteOnly = false;
			topicProtected = true;
			userLimit = 0;
			creationTime = time(NULL);
		}
		const std::map<int, Client*>& getMembers() const;
		const std::string	getInfos(int fd) const;
		const std::string	getModes() const;
		void				setinviteOnly(bool enable);
		void				setTopicProtected(bool enable);
		void				setTopic(const std::string &topic);
		const std::string	getTopic() const;
		bool				isTopicProtected() const;
		void				setKey(const std::string &key, bool enable);
		void				addOperator(int fd);
		void				deleteOperator(int fd);
		void				setLimit(size_t limit);
		size_t 				getUserLimit() const;
		const std::string	getName() const;
		bool				isMember(int fd) const;
		bool				isOperator(int fd) const;
		void				broadcast(Server &server, const std::string& message, Client &client);
		void				setTopicSetter(const std::string &setter);
		void				setTopicTime(time_t t);
		const std::string&	getTopicSetter() const;
		std::string			getTopicTime() const;

		const std::string&	getKey() const;
		void				addMember(Client* client);
		bool				isInviteOnly() const;
		bool 				isInvited(int fd) const;
		void				removeMember(int fd, Server& server);
		void				addInvite(int fd);
};

#endif