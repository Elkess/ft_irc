#include "../include/Bot.hpp"
#include <cstdlib>

int main(int ac, char **av)
{
	if (ac != 4)
	{
		std::cerr << "Usage: ./ircbot <ip> <port> <password>\n";
		return (1);
	}
	Bot bot(
		av[1],
		std::atoi(av[2]),
		av[3]
	);

	bot.connectToServer();
	bot.authenticate();
	bot.run();

	return (0);
}