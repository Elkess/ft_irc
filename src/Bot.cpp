#include "../include/Bot.hpp"

Bot::Bot() : name ("Ayzon")
{}

Bot::~Bot()
{}

std::string Bot::getName() const
{
	return (name);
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
	return ("Unknown command.");
}

std::string Bot::getTime() const
{
	std::time_t raw_time = std::time(NULL);
	return (std::ctime(&raw_time));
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
		"Ayzon commands:\n"
		"help\n"
		"time\n"
		"date\n"
		"joke\n"
		"quote\n"
		"fortune\n"
		"ready?\n"
		"server\n"
		"how are you?"
	);
}

std::string Bot::getJoke() const
{
	std::string jokes[] =
	{
		"What do we call a bear with no teeth?\nA gummy bear!",
		"What do rich people say when they tickle babies?\n“Gucci, Gucci, goo.”",
		"I had a joke about paper today, but it was tearable.",
		"I found a book called How to Solve 50%/ of Your Problems, so I bought 2.",
		"I'm on a seafood diet. I see food and I eat it :)",
		"your wallet is like an onion... opening it makes you cry.",
		"I told my doctor I broke my arm in two places...\nhe told me to stop going to those places."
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
		"“Less is more.”",
		"“What we think, we become.”",
		"“Be the change you wish to see in the world.”",
		"“A person either hates losing enough to change or he hates changing enough to lose.”",
		"“Every defeat is just a step closer to your next victory.”",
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
		"you didn't come this far to only come this far.",
		"Do it scared.",
		"Look how far you've come.",
		"Be careful who you trust. Salt and sugar look the same.",
		"You will find what you're looking for... right after you stop looking for it.",
		"A duck's quack doesn't echo. Neither does your advice.",
		"Your WiFi signal will be strong today. Your willpower, not so much.",
		"You opened the wrong cookie. This fortune was meant for someone cooler.",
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
		"Don't ask me; ask the compiler, he knows better then me.",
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
