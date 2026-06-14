#ifndef BOT_HPP
# define BOT_HPP

# include <string>
# include <ctime>

class Bot {
	private:
		std::string name;

	public:
		Bot();
		~Bot();

		std::string getName() const;
		std::string generateReply(const std::string& msg);

		std::string getTime() const;
		std::string getDate() const;
		std::string getHelp() const;
		std::string getJoke() const;
		std::string getQuote() const;
		std::string getFortune() const;
		std::string getStatus() const;
		std::string getDefinition() const;	
};

#endif