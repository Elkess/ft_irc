#include "../include/Server.hpp"
#include <cstdlib>
#include <climits>
#include <cerrno>

int main(int ac, char **av)
{
	if (ac != 3)
	{
		std::cerr << "Usage: ./ircserv <port> <password>\n";
		return (1);
	}

	char *endptr;
	errno = 0;
	long port_l = std::strtol(av[1], &endptr, 10);

	if (errno != 0 || endptr == av[1] || *endptr != '\0')
	{
		std::cerr << "Error: invalid port (not a number)\n";
		return (1);
	}
	if (port_l < 1 || port_l > 65535)
	{
		std::cerr << "Error: port must be between 1 and 65535\n";
		return (1);
	}

	std::srand(std::time(NULL));

	int port = static_cast<int>(port_l);
	std::string password = av[2];

	if (password.empty())
	{
		std::cerr << "Error: password cannot be empty\n";
		return (1);
	}

	Server server(port, password);
	try {
		server.initServer();
	}
	catch (const std::runtime_error& e) {
		std::cerr << "Caught exception: " << e.what();
	}
	return (0);
}
