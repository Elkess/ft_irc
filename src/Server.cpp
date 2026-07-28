#include "../include/Server.hpp"

Channel* Server::addChannel(const std::string& name)
{
    Channel *channel = new Channel(name);
    channels[name] = channel;
    return channel;
}

bool Server::signalReceived = false;

Server::Server() : socketFd(-1)
{}

Server::Server(int port, const std::string& password)
		: socketFd(-1), port(port), password(password)
{}

Server::~Server()
{
	if (socketFd >= 0)
		close(socketFd);

	for (std::map<int, Client*>::iterator it = clients.begin();
		it != clients.end(); ++it)
	{
		close(it->first);
		delete it->second;
	}
	for (std::map<std::string, Channel*>::iterator it = channels.begin();
		it != channels.end(); ++it)
		delete it->second;
}

void Server::initServer()
{
	// Create Socket
	socketFd = socket(AF_INET, SOCK_STREAM, 0);
	if (socketFd < 0)
		throw std::runtime_error("Error: socke() failed.\n");

	configureSocket();
	bindSocket();
	listenSocket();

	signal(SIGINT, Server::signalHandler);
	signal(SIGQUIT, Server::signalHandler);
	runServer();
}

void Server::configureSocket()
{
	int opt = 1;
	if (setsockopt(socketFd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0)
	{
		close(socketFd);
		throw std::runtime_error("Error: setsockopt() failed.\n");
	}
	if (fcntl(socketFd, F_SETFL, O_NONBLOCK) == -1)
	{
		close(socketFd);
		throw std::runtime_error("Error: fcntl() failed.");
	}
}

void Server::bindSocket()
{
	struct sockaddr_in serverAddr;

	memset(&serverAddr, 0, sizeof(serverAddr));

	serverAddr.sin_family = AF_INET;
	serverAddr.sin_addr.s_addr = INADDR_ANY;
	serverAddr.sin_port = htons(port);

	if (bind(socketFd, (struct sockaddr *)&serverAddr, sizeof(serverAddr)))
	{
		close(socketFd);
		throw std::runtime_error("Error: bind() failed.\n");
	}
}

void Server::listenSocket()
{
	if (listen(socketFd, SOMAXCONN) < 0)
	{
		close(socketFd);
		throw std::runtime_error("Error: listen() failed");
	}

	struct pollfd pollfd;
	std::cout << "Server is runing on port: " << port << std::endl;
	std::cout << "Server is waiting for connections..." << std::endl;
	pollfd.fd = socketFd;
	pollfd.events = POLLIN;
	pollfd.revents = 0;
	pollfds.push_back(pollfd);
}

void Server::runServer()
{
	while (!signalReceived)
	{
		if (pollfds.empty())
		{
    		usleep(1000);
    		continue;
		}

		int ret = poll(pollfds.data(), pollfds.size(), -1);
		if (ret < 0)
		{
			if (signalReceived)
				break;
			throw std::runtime_error("Error: poll() failed.");
		}

		for (size_t i = 0; i < pollfds.size(); )
		{
			short &re = pollfds[i].revents;
			int fd = pollfds[i].fd;

			if (re & POLLIN)
			{
				if (fd == socketFd)
					acceptNewClient();
				else
				{
					size_t oldSize = pollfds.size();

					receiveData(fd);

					if (pollfds.size() < oldSize)
						continue;
				}
			}
		
			if (re & (POLLERR | POLLHUP | POLLNVAL))
			{
				if (fd == socketFd)
				{
					std::cerr << "Fatal: listening socket failure\n";
					signalReceived = true;
					return ;
				}

				removeClient(fd);
				continue;
			}
			++i;
		}
	}
}

void Server::acceptNewClient()
{
	struct sockaddr_in clientAddr;

	memset(&clientAddr, 0, sizeof(clientAddr));
	socklen_t clientAddr_len = sizeof(clientAddr);

	int client_socket_fd = accept(socketFd,
								  (struct sockaddr*)&clientAddr,
								  &clientAddr_len);

	if (client_socket_fd < 0)
	{
		if (errno == EAGAIN || errno == EWOULDBLOCK)
			return ;

		std::cerr << "Error: accept() failed.\n";
		return ;
	}

	if (fcntl(client_socket_fd, F_SETFL, O_NONBLOCK) == -1)
	{
		close(client_socket_fd);
		throw std::runtime_error("Error: fcntl() failed.");
	}

	clients[client_socket_fd] = new Client(client_socket_fd);

	std::cout << "New client connected: "
			  << client_socket_fd << std::endl;

	struct pollfd pollfd;
	pollfd.fd = client_socket_fd;
	pollfd.events = POLLIN;
	pollfd.revents = 0;

	pollfds.push_back(pollfd);
}

void Server::receiveData(int _fd)
{
	char	buffer[1024];

	ssize_t bytes = recv(_fd, buffer, sizeof(buffer) - 1, 0);
	if (bytes == 0)
	{
		std::cout << "Client disconnected\n";
		removeClient(_fd);
		return ;
	}

	if (bytes < 0)
	{
		if (errno == EAGAIN || errno == EWOULDBLOCK)
			return ;

		removeClient(_fd);
		return ;
	}

	buffer[bytes] = '\0';

	std::map<int, Client*>::iterator it = clients.find(_fd);

	if (it == clients.end())
		return ;

	Client* client = it->second;
	client->appendBuffer(buffer);

	std::string& data = client->getBuffer();
	size_t pos;

	while ((pos = data.find('\n')) != std::string::npos)
	{
		std::string line = data.substr(0, pos);

		if (!line.empty() && line[line.size() - 1] == '\r')
			line.erase(line.size() - 1);

		if (!line.empty())
		{
			Message msg = parseMessage(line);
			executeCommand(*this, client, msg);
		}

		data.erase(0, pos + 1);
	}
}

void Server::removeClient(int _fd)
{
	close(_fd);

	std::map<int, Client*>::iterator it = clients.find(_fd);
	if (it != clients.end())
	{
		delete it->second;
		clients.erase(it);
	}

	for (size_t i = 0; i < pollfds.size(); ++i)
	{
		if (pollfds[i].fd == _fd)
		{
			pollfds.erase(pollfds.begin() + i);
			break;
		}
	}
}

void Server::signalHandler(int signum)
{
	(void)signum;
	signalReceived = true;
}

const std::string& Server::getPassword() const
{
	return (password);
}

std::map<int, Client*>& Server::getClients()
{
	return (clients);
}

std::map<std::string, Channel*>& Server::getChannels() // DON'T PUSH
{
	return (this->channels);
}

void Server::sendToClient(Client* client, const std::string& msg)
{
	if (!client)
		return ;

	size_t totalSent = 0;
	size_t len = msg.size();
	int fd = client->getFd();

	while (totalSent < len)
	{
		ssize_t sent = send(fd, msg.c_str() + totalSent, len - totalSent, 0);

		if (sent > 0)
		{
			totalSent += sent;
			continue;
		}

		if (sent == -1)
		{
			if (errno == EINTR)
				continue;

			if (errno == EAGAIN || errno == EWOULDBLOCK)
			{
				std::cerr
					<< "Warning: send buffer full for fd "
					<< fd << "\n";
				return ;
			}

			removeClient(fd);
			return ;
		}
	}
}

bool Server::nicknameExists(const std::string& nick)
{
	return (findClientByNick(this->clients, nick) != NULL);
}
