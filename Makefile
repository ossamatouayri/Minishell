# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: aabouriz <aabouriz@student.1337.ma>        +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/03/08 01:25:17 by ostouayr          #+#    #+#              #
#    Updated: 2025/05/09 17:52:42 by aabouriz         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# Compiler and flags
NAME        = minishell
CC          = cc
CFLAGS      = -Wall -Wextra -Werror -I.

# Directories
BUILTINS_DIR     = ./src/builtins
PARSER_DIR   = ./src/parsing
EXECUTION_DIR   = ./src/execution

# Files and objects
SRCS        = main.c   $(PARSER_DIR)/utils.c $(PARSER_DIR)/utils1.c $(PARSER_DIR)/utils2.c \
						$(PARSER_DIR)/utils3.c $(PARSER_DIR)/utils4.c $(PARSER_DIR)/utils5.c \
						$(PARSER_DIR)/utils6.c $(PARSER_DIR)/utils7.c \
						$(BUILTINS_DIR)/b_echo.c $(BUILTINS_DIR)/b_exit.c $(BUILTINS_DIR)/b_cd.c \
						$(BUILTINS_DIR)/b_env.c $(BUILTINS_DIR)/b_pwd.c $(BUILTINS_DIR)/b_unset.c \
						$(BUILTINS_DIR)/b_export.c $(BUILTINS_DIR)/b_export_utils.c $(BUILTINS_DIR)/get_env_value.c \
						$(EXECUTION_DIR)/tree_charger.c $(EXECUTION_DIR)/execute.c $(EXECUTION_DIR)/execution_utils.c
OBJS        = $(SRCS:.c=.o)

# Libraries
LIBFT       = libft/libft.a

# Cleanup
RM          = rm -f

# Targets
all: $(NAME)

$(NAME): $(SRCS) $(LIBFT)
	@echo "- Compiling $(NAME)..."
	@$(CC) $(CFLAGS) $(SRCS) $(LIBFT) -lreadline -o $(NAME)
	@echo "# $(NAME) compiled successfully!"

$(LIBFT):
	@echo "- Building libft..."
	@make bonus -s -C libft

clean:
	@echo "- Cleaning object files..."
	@$(MAKE) clean -s -C libft
	@echo "# Object files cleaned."

fclean: clean
	@echo "- Removing $(NAME)..."
	@$(MAKE) fclean -s -C libft
	@$(RM) $(NAME)
	@echo "# $(NAME) removed."

re: fclean all

run:re
	make clean
	clear
	@./minishell

easy:re
	make clean
	clear
