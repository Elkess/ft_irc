#include "../include/Utils.hpp"

Message parseMessage(const std::string& line)
{
    Message msg;

    size_t pos = line.find(' ');

    if (pos == std::string::npos)
    {
        msg.command = line;
        return (msg);
    }

    msg.command = line.substr(0, pos);

    while (pos < line.size() && line[pos] == ' ')
        pos++;

    size_t start = pos;

    pos = line.find(':', start);

    std::stringstream ss(line.substr(start, pos - start));
    std::string token;

    while (std::getline(ss, token, ' '))
    {
        if (!token.empty())
            msg.args.push_back(token);
    }

    if (pos != std::string::npos)
        msg.trailing = line.substr(pos + 1);

    return (msg);
}


