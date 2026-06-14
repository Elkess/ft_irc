#ifndef CHANNEL_HPP
#define CHANNEL_HPP

# include <string>
# include <map>
# include <set>
# include "Client.hpp"

class Channel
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
		std::time_t				creationTime; // channel creation time
    public:
		Channel(){};
		~Channel(){};

		const std::string	getInfos(const std::string& nick);
		const std::string	getModes();
};

#endif