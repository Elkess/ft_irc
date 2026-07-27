#include "../include/Bot.hpp"

Bot::Bot(const std::string& ip, int port,
	const std::string& password)
	: _socketFd(-1), _serverIp(ip),
	_port(port), _password(password),
	_nickname("Ayzon"), _username("bot"),
	_startTime(std::time(NULL))
{}

Bot::~Bot()
{
	if (_socketFd >= 0)
		close(_socketFd);
}

void Bot::connectToServer()
{
	_socketFd = socket(AF_INET, SOCK_STREAM, 0);

	if (_socketFd < 0)
		throw std::runtime_error("Error: socket() failed.\n");

	sockaddr_in addr;

	memset(&addr, 0, sizeof(addr));

	addr.sin_family = AF_INET;
	addr.sin_port = htons(_port);
	addr.sin_addr.s_addr = inet_addr(_serverIp.c_str());

	if (connect(
		_socketFd,
		(sockaddr*)&addr,
		sizeof(addr)) < 0)
	{
		throw std::runtime_error("Error: connect() failed.\n");
	}
}

void Bot::authenticate()
{
	sendRaw(
		"PASS " + _password + "\r\n"
	);

	sendRaw(
		"NICK " + _nickname + "\r\n"
	);

	sendRaw(
		"USER "
		+ _username +
		" localhost localhost :IRC Bot\r\n"
	);
}

void Bot::sendRaw(const std::string& msg)
{
	ssize_t n = send(_socketFd, msg.c_str(),
		msg.size(), 0);

	if (n < 0)
		throw std::runtime_error("Error: send() failed.\n");
}

void Bot::run()
{
	char buffer[1024];

	while (true)
	{
		ssize_t bytes = recv(
			_socketFd,
			buffer,
			sizeof(buffer) - 1,
			0
		);

		if (bytes == 0)
			break;

		if (bytes < 0)
			throw std::runtime_error("Error: recv() failed.\n");	

		buffer[bytes] = '\0';

		_buffer += buffer;

		size_t pos;

		while ((pos = _buffer.find("\r\n"))
				!= std::string::npos)
		{
			std::string line =
				_buffer.substr(0, pos);

			handleLine(line);

			_buffer.erase(0, pos + 2);
		}
	}
}

void Bot::handleLine(const std::string& line)
{
	IRCMessage msg = parseIRCMessage(line);

	if (msg.command == "464")
		throw std::logic_error("Authentication failed: Password incorrect.\n");

	handleMessage(msg);	
}

void Bot::handleMessage(const IRCMessage& msg)
{
	if (msg.command == "PING")
		handlePing(msg);

	else if (msg.command == "PRIVMSG")
		handlePrivmsg(msg);

	else if (msg.command == "001")
	{
		sendRaw(
			"JOIN #general\r\n"
		);
	}
}

void Bot::handlePing(const IRCMessage& msg)
{
	sendRaw("PONG :" + msg.trailing + "\r\n");
}

void Bot::handlePrivmsg(const IRCMessage& msg)
{
	if (msg.args.empty())
		return ;

	std::string target = msg.args[0];

	std::string reply = generateReply(msg.trailing, msg.prefix);

	if (target == _nickname)
	{
		size_t ex = msg.prefix.find('!');
		if (ex != std::string::npos)
			target = msg.prefix.substr(0, ex);
		else
			target = msg.prefix;
	}

	if (reply.empty())
		return ;

	sendRaw("PRIVMSG " + target + " :"
		+ reply + "\r\n");
}

std::string Bot::generateReply(const std::string& msg, std::string prefix)
{
	if (msg == "help")
		return (getHelp());
	if (msg == "time")
		return (getTime());
	if (msg == "date")
		return (getDate());
	if (msg == "uptime")
		return getUptime();
	if (msg == "whoami")
		return getWhoami(prefix);
	if (msg == "joke")
		return (getJoke());
	if (msg == "quote")
		return (getQuote());
	if (msg == "fortune")
		return (getFortune());

	return ("Unknown command. Type 'help' for a list of commands.");
}

std::string Bot::getHelp() const
{
	return (
		"Ayzon commands: "
		"help | time | date | uptime | whoami | joke | quote | fortune"
	);
}

std::string Bot::getTime() const
{
	std::time_t raw_time = time(NULL);
	std::string t = std::ctime(&raw_time);
	if (!t.empty() && t[t.size() - 1] == '\n')
		t.erase(t.size() - 1);
	return (t);
}

std::string Bot::getDate() const
{
	std::time_t raw_time = time(NULL);
	std::tm* time_info = std::localtime(&raw_time);

	char buffer[80];
	std::strftime(buffer, sizeof(buffer), "%Y-%m-%d", time_info);

	return (buffer);
}

std::string Bot::getUptime() const
{
	long elapsed = std::time(NULL) - _startTime;

	long days = elapsed / 86400;
	elapsed %= 86400;

	long hours = elapsed / 3600;
	elapsed %= 3600;

	long minutes = elapsed / 60;
	long seconds = elapsed % 60;

	std::stringstream ss;

	if (days)
		ss << days << "d ";

	ss << hours << "h " << minutes << "m " << seconds << "s";

	return (ss.str());
}

std::string Bot::getWhoami(std::string prefix) const
{
	std::string nick;
	std::string user;
	std::string host;

	size_t ex = prefix.find('!');
	size_t at = prefix.find('@');

	if (ex != std::string::npos)
		nick = prefix.substr(0, ex);
	else
		nick = prefix;

	if (ex != std::string::npos && at != std::string::npos)
		user = prefix.substr(ex + 1, at - ex - 1);

	if (at != std::string::npos)
		host = prefix.substr(at + 1);

	return ("Nickname: " + nick +
		   "\n Username: " + user +
		   "\n Host: " + host);
}

std::string Bot::getJoke() const
{
	static std::vector<std::string> jokes;
	static size_t jokeIndex = 0;

	if (jokes.empty())
	{
		jokes.push_back("What do we call a bear with no teeth? A gummy bear!");
		jokes.push_back("I had a joke about paper today, but it was tearable.");
		jokes.push_back("I found a book called How to Solve 50% of Your Problems, so I bought 2.");
		jokes.push_back("I'm on a seafood diet. I see food and I eat it :)");
		jokes.push_back("Your wallet is like an onion... opening it makes you cry.");
		jokes.push_back("I told my doctor I broke my arm in two places. He told me to stop going to those places.");

		std::random_shuffle(jokes.begin(), jokes.end());
	}

	return (getRandomItem(jokes, jokeIndex));
}

std::string Bot::getQuote() const
{
	static std::vector<std::string> quotes;
	static size_t quoteIndex = 0;

	if (quotes.empty())
	{
		quotes.push_back("You only live once, but if you do it right, once is enough.");
		quotes.push_back("Be the change that you wish to see in the world.");
		quotes.push_back("If you tell the truth, you don't have to remember anything.");
		quotes.push_back("Live as if you were to die tomorrow. Learn as if you were to live forever.");
		quotes.push_back("A winner is often simply a loser who tried one more time.");
		quotes.push_back("Less is more.");
		quotes.push_back("What we think, we become.");
		quotes.push_back("Every defeat is just a step closer to your next victory.");
		quotes.push_back("The art of life is not controlling what happens to us, but using what happens to us.");

		std::random_shuffle(quotes.begin(), quotes.end());
	}

	return (getRandomItem(quotes, quoteIndex));
}

std::string Bot::getFortune() const
{
	static std::vector<std::string> fortunes;
	static size_t fortuneIndex = 0;

	if (fortunes.empty())
	{
		fortunes.push_back("Don't hold onto things that require a tight grip.");
		fortunes.push_back("You didn't come this far to only come this far.");
		fortunes.push_back("Do it scared.");
		fortunes.push_back("Look how far you've come.");
		fortunes.push_back("Be careful who you trust. Salt and sugar look the same.");
		fortunes.push_back("You will find what you're looking for... right after you stop looking for it.");
		fortunes.push_back("You will fix a bug by creating a bigger bug.");

		std::random_shuffle(fortunes.begin(), fortunes.end());
	}

	return (getRandomItem(fortunes, fortuneIndex));
}

std::string Bot::getRandomItem(std::vector<std::string>& items,
								size_t& index) const
{
	if (index >= items.size())
	{
		std::random_shuffle(items.begin(), items.end());
		index = 0;
	}

	return items[index++];
}
