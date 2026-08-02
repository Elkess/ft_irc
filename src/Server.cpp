#include "../include/Server.hpp"

static std::string joinCaps(const std::vector<std::string>& caps)
{
	std::string joined;

	for (size_t i = 0; i < caps.size(); ++i)
	{
		if (i != 0)
			joined += " ";
		joined += caps[i];
	}
	return (joined);
}

Channel* Server::addChannel(const std::string& name)
{
	channels.insert(std::make_pair(name, Channel(name)));

	return (&channels[name]);
}

bool Server::signalReceived = false;

Server::Server() : socketFd(-1)
{
	supportedCaps.push_back("multi-prefix");
}

Server::Server(int port, const std::string& password)
		: socketFd(-1), port(port), password(password)
{
	supportedCaps.push_back("multi-prefix");
}

Server::~Server()
{
	if (socketFd >= 0)
		close(socketFd);

	for (std::map<int, Client>::iterator it = clients.begin();
		it != clients.end(); ++it)
	{
		close(it->first);
	}
}

void Server::initServer()
{
	socketFd = socket(AF_INET, SOCK_STREAM, 0);
	if (socketFd < 0)
		throw std::runtime_error("Error: socket() failed.\n");

	configureSocket();
	bindSocket();
	listenSocket();

	signal(SIGINT, Server::signalHandler);
	signal(SIGQUIT, Server::signalHandler);
	signal(SIGPIPE, SIG_IGN);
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
		throw std::runtime_error("Error: fcntl() failed.\n");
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
		throw std::runtime_error("Error: listen() failed.\n");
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
			throw std::runtime_error("Error: poll() failed.\n");
		}

		for (size_t i = 0; i < pollfds.size(); )
		{
			int fd = pollfds[i].fd;

			if (pollfds[i].revents & POLLIN)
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
		
			if (pollfds[i].revents & (POLLERR | POLLHUP | POLLNVAL))
			{
				if (fd == socketFd)
				{
					std::cout << "Fatal: listening socket failure\n";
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
		std::cout << "Error: accept() failed.\n";
		return ;
	}

	if (fcntl(client_socket_fd, F_SETFL, O_NONBLOCK) == -1)
	{
		close(client_socket_fd);
		throw std::runtime_error("Error: fcntl() failed.\n");
	}

	clients[client_socket_fd] = Client(client_socket_fd);

	char ip[INET_ADDRSTRLEN];

	inet_ntop(AF_INET, &(clientAddr.sin_addr), ip,
				INET_ADDRSTRLEN);

	clients[client_socket_fd].setIpAddress(ip);

	std::cout << "New client connected: "
			  << client_socket_fd << std::endl;

	struct pollfd pollfd;
	pollfd.fd = client_socket_fd;
	pollfd.events = POLLIN;
	pollfd.revents = 0;

	pollfds.push_back(pollfd);
}

void Server::receiveData(int fd)
{
	char buffer[1024];

	ssize_t bytes = recv(fd, buffer, sizeof(buffer) - 1, 0);
	if (bytes == 0)
	{
		std::cout << "Client disconnected\n";
		removeClient(fd);
		return;
	}

	if (bytes < 0)
	{
		std::cout << "Connection lost with client " << fd
				  << " while receiving data" << std::endl;
		removeClient(fd);
		return;
	}

	buffer[bytes] = '\0';

	std::map<int, Client>::iterator it = clients.find(fd);
	if (it == clients.end())
		return;

	it->second.appendBuffer(buffer);

	while (true)
	{
		it = clients.find(fd);
		if (it == clients.end())
			return;

		std::string &data = it->second.getBuffer();

		size_t pos = data.find('\n');
		if (pos == std::string::npos)
			break;

		std::string line = data.substr(0, pos);
		data.erase(0, pos + 1);

		if (!line.empty() && line[line.size() - 1] == '\r')
			line.erase(line.size() - 1);

		if (line.empty())
			continue;

		Message msg = parseMessage(line);
		if (line.length() > 510)
		{
			sendToClient(&it->second, ":ircserv 417 " + it->second.getNickname() + " :Input line was too long\r\n");
			return ;
		}

		executeCommand(*this, &it->second, msg);
	}
}

void Server::removeClient(int _fd)
{
	std::map<std::string, Channel>::iterator ch = channels.begin();

	while (ch != channels.end())
	{
		ch->second.removeMember(_fd, *this);

		if (ch->second.getMembers().empty())
			channels.erase(ch++);
		else
			++ch;
	}

	std::map<int, Client>::iterator clientIt = clients.find(_fd);
	if (clientIt != clients.end())
		clients.erase(clientIt);

	for (std::vector<pollfd>::iterator p = pollfds.begin();
		 p != pollfds.end(); ++p)
	{
		if (p->fd == _fd)
		{
			pollfds.erase(p);
			break;
		}
	}

	close(_fd);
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

std::map<int, Client>& Server::getClients()
{
	return (clients);
}

std::map<std::string, Channel>& Server::getChannels()
{
	return (channels);
}

const std::vector<std::string>& Server::getSupportedCaps() const
{
	return (supportedCaps);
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
			std::cout << "Connection lost with client " << fd
				<< " while sending data" << std::endl;
			removeClient(fd);
			return ;
		}
	}
}

bool Server::nicknameExists(const std::string& nick)
{
	return (findClientByNick(clients, nick) != NULL);
}

bool Server::hasSupportedCapability(const std::string& cap) const
{
	for (size_t i = 0; i < supportedCaps.size(); ++i)
	{
		if (supportedCaps[i] == cap)
			return (true);
	}
	return (false);
}

bool Server::addSupportedCapability(const std::string& cap)
{
	if (hasSupportedCapability(cap))
		return (false);
	supportedCaps.push_back(cap);
	std::vector<std::string> changes;
	changes.push_back(cap);
	advertiseCapNew(changes);
	return (true);
}

bool Server::removeSupportedCapability(const std::string& cap)
{
	for (std::vector<std::string>::iterator it = supportedCaps.begin();
		it != supportedCaps.end(); ++it)
	{
		if (*it != cap)
			continue;
		supportedCaps.erase(it);
		std::vector<std::string> changes;
		changes.push_back(cap);
		advertiseCapDel(changes);
		for (std::map<int, Client>::iterator clientIt = clients.begin();
			clientIt != clients.end(); ++clientIt)
		{
			clientIt->second.removeCapability(cap);
		}
		return (true);
	}
	return (false);
}

void Server::advertiseCapNew(const std::vector<std::string>& caps)
{
	if (caps.empty())
		return ;

	const std::string list = joinCaps(caps);
	for (std::map<int, Client>::iterator it = clients.begin();
		it != clients.end(); ++it)
	{
		Client* client = &it->second;
		if (!client)
			continue;
		if (!client->isCapNegotiating() && client->getCapVersion() < 302)
			continue;
		sendToClient(client, ":ircserv CAP * NEW :" + list + "\r\n");
	}
}

void Server::advertiseCapDel(const std::vector<std::string>& caps)
{
	if (caps.empty())
		return ;

	const std::string list = joinCaps(caps);
	for (std::map<int, Client>::iterator it = clients.begin();
		it != clients.end(); ++it)
	{
		Client* client = &it->second;
		if (!client)
			continue;
		if (!client->isCapNegotiating() && client->getCapVersion() < 302)
			continue;
		sendToClient(client, ":ircserv CAP * DEL :" + list + "\r\n");
	}
}

void Server::broadcastNickChange(Client* client,
	const std::string& oldNick,
	const std::string& newNick)
{
	std::string message = ":" + oldNick + "!" +
		client->getUsername() + "@" +
		client->getIpAddress() +
		" NICK :" + newNick + "\r\n";

	std::set<Client*> recipients;

	for (std::map<std::string, Channel>::iterator it = channels.begin();
		 it != channels.end(); ++it)
	{
		Channel* channel = &it->second;

		if (channel->isMember(client->getFd()))
		{
			const std::map<int, Client*>& members = channel->getMembers();

			for (std::map<int, Client*>::const_iterator it = members.begin();
	 			it != members.end(); ++it)
			{
				recipients.insert(it->second);
			}
		}
	}

	for (std::set<Client*>::iterator it = recipients.begin();
		 it != recipients.end(); ++it)
	{
		sendToClient(*it, message);
	}
}
