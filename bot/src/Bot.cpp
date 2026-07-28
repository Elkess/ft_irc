#include "../include/Bot.hpp"

Bot::Bot(const std::string& ip, int port,
	const std::string& password)
	: _socketFd(-1), _serverIp(ip),
	_port(port), _password(password),
	_nickname("Ayzon"), _username("bot")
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
		throw std::runtime_error("socket failed");

	sockaddr_in addr;

	memset(&addr, 0, sizeof(addr));

	addr.sin_family = AF_INET;
	addr.sin_port = htons(_port);
	addr.sin_addr.s_addr = inet_addr(_serverIp.c_str());

	if (connect(
		_socketFd,
		(sockaddr*)&addr,
		sizeof(addr)
	) < 0)
	{
		throw std::runtime_error("connect failed");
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
	send(_socketFd, msg.c_str(),
		msg.size(), 0);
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

		if (bytes <= 0)
			break;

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
	handleMessage(msg);	
}

void Bot::handleMessage(
	const IRCMessage& msg
)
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

	std::string reply = generateReply(msg.trailing);

	if (reply.empty())
		return ;

	sendRaw("PRIVMSG " + target + " :"
		+ reply + "\r\n");
}

std::string Bot::generateReply(const std::string& msg)
{
	if (msg == "help")
		return (getHelp());
	if (msg == "time")
		return (getTime());
	if (msg == "date")
		return (getDate());
	if (msg == "joke")
		return (getJoke());
	if (msg == "quote")
		return (getQuote());
	if (msg == "fortune")
		return (getFortune());
	if (msg == "ready?")
		return (getStatus());
	if (msg == "who are you?")
		return (getDefinition());
	return ("Unknown command. Type 'help' for a list of commands.");
}

std::string Bot::getTime() const
{
	std::time_t raw_time = std::time(NULL);
	std::string t = std::ctime(&raw_time);
	if (!t.empty() && t[t.size() - 1] == '\n')
		t.erase(t.size() - 1);
	return (t);
}

std::string Bot::getDate() const
{
    std::time_t raw_time = std::time(NULL);
    std::tm* time_info = std::localtime(&raw_time);

    char buffer[80];
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d", time_info);

    return (buffer);
}

std::string Bot::getHelp() const
{
	return (
		"Ayzon commands: "
		"help | time | date | joke | quote | fortune | ready? | who are you?"
	);
}

std::string Bot::getJoke() const
{
	std::string jokes[] =
	{
		"What do we call a bear with no teeth? A gummy bear!",
		"I had a joke about paper today, but it was tearable.",
		"I found a book called How to Solve 50% of Your Problems, so I bought 2.",
		"I'm on a seafood diet. I see food and I eat it :)",
		"Your wallet is like an onion... opening it makes you cry.",
		"I told my doctor I broke my arm in two places. He told me to stop going to those places."
	};

	int size = sizeof(jokes) / sizeof(jokes[0]);
	return (jokes[std::rand() % size]);
}

std::string Bot::getQuote() const
{
	std::string answers[] =
	{
		"You only live once, but if you do it right, once is enough.",
		"Be the change that you wish to see in the world.",
		"If you tell the truth, you don't have to remember anything.",
		"Live as if you were to die tomorrow. Learn as if you were to live forever.",
		"A winner is often simply a loser who tried one more time.",
		"Less is more.",
		"What we think, we become.",
		"Every defeat is just a step closer to your next victory.",
		"The art of life is not controlling what happens to us, but using what happens to us."
	};

	int size = sizeof(answers) / sizeof(answers[0]);
	return (answers[std::rand() % size]);
}

std::string Bot::getFortune() const
{
	std::string answers[] =
	{
		"Don't hold onto things that require a tight grip.",
		"You didn't come this far to only come this far.",
		"Do it scared.",
		"Look how far you've come.",
		"Be careful who you trust. Salt and sugar look the same.",
		"You will find what you're looking for... right after you stop looking for it.",
		"Your WiFi signal will be strong today. Your willpower, not so much.",
		"Today you will fix a bug by creating a bigger bug."
	};

	int size = sizeof(answers) / sizeof(answers[0]);
	return (answers[std::rand() % size]);
}

std::string Bot::getStatus() const
{
	std::string answers[] =
	{
		"No.",
		"Almost.",
		"If you are.",
		"Ask again after you feel that you are ready.",
		"Don't ask me; ask the compiler, he knows better than me.",
	};

	int size = sizeof(answers) / sizeof(answers[0]);
	return (answers[std::rand() % size]);
}

std::string Bot::getDefinition() const
{
	std::string answers[] =
	{
		"I am Ayzon, keeper of sockets and destroyer of bugs.",
		"I am Ayzon. I watch every segmentation fault.",
		"I am Ayzon. I survived ft_irc so you don't have to.",
		"I am Ayzon, observer of clients and channels."
	};

	int size = sizeof(answers) / sizeof(answers[0]);
	return (answers[std::rand() % size]);
}
