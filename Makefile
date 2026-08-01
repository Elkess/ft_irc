# Resources:
#------------------------------------------------------------------------------#

## Output:
NAME		=	ircserv

## Directories:
D_OBJS		=	objs_and_deps
I_ROOT		=	include
D_ROOT		=	src

## C++ Files:
F_ROOT		=	main.cpp \
				Channel.cpp \
				Client.cpp \
				Server.cpp \
				Utils.cpp \
				Commands/CmdAuthenticate.cpp \
				Commands/CmdChannel.cpp \
				Commands/CmdMessage.cpp \
				Commands/CmdMode.cpp \
				Commands/CmdPrivmsg.cpp \
				Commands/CmdTopic.cpp \

# Compilation:
#------------------------------------------------------------------------------#

## Shell Commands:
CXX			=	c++
CXXFLAGS	=	-Wall -Wextra -Werror -std=c++98 -MMD -fsanitize=address
RM			=	rm -rf

## Includes:
INCLUDES	=	-I$(I_ROOT)

## Sources:
SRCS		=	$(addprefix $(D_ROOT)/,$(F_ROOT))

# Objects and Dependencies:
#------------------------------------------------------------------------------#

OBJS		=	$(patsubst $(D_ROOT)/%.cpp,$(D_OBJS)/%.o,$(SRCS))
DEPS		=	$(OBJS:.o=.d)

# Rules:
#------------------------------------------------------------------------------#

all: $(NAME)

$(NAME): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(NAME)
	@echo "\033[32m✔ Compilation successful!\033[0m"

$(D_OBJS):
	@mkdir -p $(D_OBJS)
	@mkdir -p $(D_OBJS)/Commands

$(D_OBJS)/%.o: $(D_ROOT)/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

clean:
	$(RM) $(D_OBJS)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re

-include $(DEPS)