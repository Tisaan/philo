# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: tseche <tseche@student.42.fr>              +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/10/13 23:39:11 by tseche            #+#    #+#              #
#    Updated: 2026/03/31 13:48:08 by tseche           ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# --- Colors ---
RED    := \033[0;31m
GREEN  := \033[0;32m
YELLOW := \033[0;33m
BLUE   := \033[0;34m
PURPLE := \033[0;35m
CYAN   := \033[0;36m
NC     := \033[0m # No Color

NAME = philo
CFLAGS = -Wall -Werror -Wextra -g 
CC	= cc
SRCDIR = ./srcs
SRCS = \
	$(SRCDIR)/check.c \
	$(SRCDIR)/init.c \
	$(SRCDIR)/main.c \
	$(SRCDIR)/parsing.c \
	$(SRCDIR)/routine.c \
	$(SRCDIR)/utils.c \

OBJS= %.o:%.c

$(NAME): all

all: 
	@echo "$(BLUE)🔗 Creating Executable $(NAME) ...$(NC)"
	@$(CC) $(CFLAGS) $(SRCS) -o $(NAME)
	@echo "$(GREEN)✅ Created $(NAME)$(NC)"

%.o : %.c
	@$(CC) $(CFLAGS) -c $< -o $@
	
clean: 
	@echo "$(RED)🧹 Cleaning...$(NC)"
	@rm -rf $(OBJS)

fclean: clean
	@echo "$(RED)🗑️ Removing Executable...$(NC)"
	@rm -rf $(NAME)

re: fclean all

credit:
	@echo "SO a pchazalm"

help:
	@echo "$(PURPLE)=== Makefile Help ===$(NC)"
	@echo "$(PURPLE)all:$(NC) Build the library"
	@echo "$(PURPLE)clean:$(NC) Remove object files"
	@echo "$(PURPLE)fclean:$(NC) Remove object files and library"
	@echo "$(PURPLE)re:$(NC) Rebuild the executable from scratch"
	@echo "$(PURPLE)help:$(NC) Show this help message"
	@echo "$(PURPLE)credit:$(NC) Show the people who help with this project"
	

.PHONY: all clean fclean re credit help