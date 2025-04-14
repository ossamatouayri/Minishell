# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: aabouriz <aabouriz@student.1337.ma>        +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/03/08 01:25:17 by ostouayr          #+#    #+#              #
#    Updated: 2025/04/14 18:58:49 by aabouriz         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# Compiler and flags
NAME        = minishell
CC          = cc
CFLAGS      = -Wall -Wextra -Werror -I.

# Directories
BUILTINS_DIR     = ./src/builtins
PARSER_DIR   = ./src/parsing

# Files and objects
SRCS        = main.c   $(PARSER_DIR)/utils.c $(PARSER_DIR)/utils1.c $(BUILTINS_DIR)/builtins1.c
OBJS        = $(SRCS:.c=.o)

# Libraries
LIBFT       = libft/libft.a

# Cleanup
RM          = rm -f

# Targets
all: $(NAME)

$(NAME): $(OBJS) $(LIBFT)
	@echo "- Compiling $(NAME)..."
	@$(CC) $(CFLAGS) $(OBJS) $(LIBFT) -lreadline -o $(NAME)
	@echo "# $(NAME) compiled successfully!"

$(LIBFT):
	@echo "- Building libft..."
	@make bonus -s -C libft

clean:
	@echo "- Cleaning object files..."
	@$(MAKE) clean -s -C libft
	@$(RM) $(OBJS)
	@echo "# Object files cleaned."

fclean: clean
	@echo "- Removing $(NAME)..."
	@$(MAKE) fclean -s -C libft
	@$(RM) $(NAME)
	@echo "# $(NAME) removed."

re: fclean all

easy: fclean all
	@make clean
	@clear
