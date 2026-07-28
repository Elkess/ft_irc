#include "../include/BotUtils.hpp"

IRCMessage parseIRCMessage(const std::string& line)
{
	IRCMessage msg;

	size_t pos = 0;

	// Parse prefix
	if (!line.empty() && line[0] == ':')
	{
		pos = line.find(' ');

		if (pos == std::string::npos)
			return msg;

		msg.prefix = line.substr(1, pos - 1);
		pos++;
	}

	// Parse command
	size_t cmdEnd = line.find(' ', pos);

	if (cmdEnd == std::string::npos)
	{
		msg.command = line.substr(pos);
		return msg;
	}

	msg.command = line.substr(pos, cmdEnd - pos);
	pos = cmdEnd + 1;

	// Parse arguments and trailing
	while (pos < line.size())
	{
		if (line[pos] == ':')
		{
			msg.trailing = line.substr(pos + 1);
			break;
		}

		size_t next = line.find(' ', pos);

		if (next == std::string::npos)
		{
			msg.args.push_back(line.substr(pos));
			break;
		}

		msg.args.push_back(line.substr(pos, next - pos));

		while (next < line.size() && line[next] == ' ')
			next++;

		pos = next;
	}

	return (msg);
}