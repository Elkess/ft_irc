#include "../../include/Commands.hpp"
#include "../../include/Server.hpp"

 void pingCommand(Server& server, Client* client, const Message& msg)
{
    std::string token;
    if (!msg.trailing.empty())
        token = msg.trailing;
    else if (!msg.args.empty())
        token = msg.args[0];
    else
        token = "ircserv";

    std::string response = ":ircserv PONG ircserv :" + token + "\r\n";
    std::cerr << "[PING] sending: " << response;
    server.sendToClient(client, response);
}