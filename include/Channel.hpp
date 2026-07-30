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
		std::string				name;
		std::string				topic;
		std::string				key;
		size_t					userLimit;
		bool					inviteOnly;
		bool					topicProtected;
		std::map<int, Client*>	members;
		std::map<int, Client*>	operators;
		std::set<int>			invited;
		time_t					creationTime;
		std::string				topicSetter;
		time_t					topicTime;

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