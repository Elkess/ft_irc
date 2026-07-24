#include "../include/Bot.hpp"
#include <cstdlib>
#include <cerrno>

int main(int ac, char **av)
{
	if (ac != 4)
	{
		std::cout << "Usage: ./ircbot <ip> <port> <password>\n";
		return (1);
	}

	if (av[1][0] == '\0' || av[2][0] == '\0' || av[3][0] == '\0')
	{
		std::cout << "Error: arguments cannot be empty.\n";
		return (1);
	}

	char *endptr;
	errno = 0;
	long port_l = std::strtol(av[2], &endptr, 10);

	if (errno != 0 || *endptr != '\0')
	{
		std::cout << "Error: invalid port (not a number)\n";
		return (1);
	}
	if (port_l < 1 || port_l > 65535)
	{
		std::cout << "Error: port must be between 1 and 65535\n";
		return (1);
	}

	std::srand(time(NULL));

	int port = static_cast<int>(port_l);

	Bot bot(
		av[1],
		port,
		av[3]
	);

	try {
		bot.connectToServer();
	}
	catch (const std::runtime_error& e) {
		std::cout << "Caught exception: " << e.what();
	}
	bot.authenticate();
	bot.run();

	return (0);
}