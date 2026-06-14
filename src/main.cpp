#include "../include/Server.hpp"

int main(int ac, char **av)
{
    if (ac != 3)
    {
        std::cerr << "Usage: ./ircserv <port> <password>\n";
        return (1);
    }

	std::srand(std::time(NULL));

    int port = atoi(av[1]);
    std::string password = av[2];

    Server server(port, password);
    try {
        server.initServer();
    }
    catch (const std::runtime_error& e) {
        std::cerr << "Caught exception: " << e.what();
    }
}