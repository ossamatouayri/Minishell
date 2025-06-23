# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: aabouriz <aabouriz@student.1337.ma>        +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/03/08 01:25:17 by ostouayr          #+#    #+#              #
#    Updated: 2025/06/23 13:18:21 by aabouriz         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME        = minishell
CC          = cc
CFLAGS      = -Wall -Wextra -Werror -fsanitize=address -g3

BUILTINS_DIR     = ./src/builtins
PARSER_DIR   = ./src/parsing
EXECUTION_DIR   = ./src/execution
SIGNALS_DIR   = ./src/signals

SRCS        = main.c   $(PARSER_DIR)/validat_syntax_err2.c $(PARSER_DIR)/validat_syntax_err.c \
						$(PARSER_DIR)/utils1.c $(PARSER_DIR)/split_with_quotes.c \
						$(PARSER_DIR)/creat_linked_list.c $(PARSER_DIR)/expand_wildcard.c\
						$(PARSER_DIR)/complete_advanced_splt.c $(PARSER_DIR)/wildcard_utils.c\
						$(PARSER_DIR)/creat_env.c $(PARSER_DIR)/advanced_split.c \
						$(PARSER_DIR)/here_doc_utils.c $(PARSER_DIR)/general_utils.c\
						$(PARSER_DIR)/remove_quotes.c $(PARSER_DIR)/expand_commands.c \
						$(PARSER_DIR)/creat_here_doc.c $(PARSER_DIR)/complete_expand_commands.c \
						$(PARSER_DIR)/sorter.c $(PARSER_DIR)/expand_commands_utils.c\
						$(PARSER_DIR)/f_expand_commands.c\
						$(BUILTINS_DIR)/b_echo.c $(BUILTINS_DIR)/b_exit.c $(BUILTINS_DIR)/b_cd.c \
						$(BUILTINS_DIR)/b_env.c $(BUILTINS_DIR)/b_pwd.c $(BUILTINS_DIR)/b_unset.c \
						$(BUILTINS_DIR)/b_export.c $(BUILTINS_DIR)/b_export_utils.c $(BUILTINS_DIR)/get_env_value.c \
						$(EXECUTION_DIR)/tree_charger.c $(EXECUTION_DIR)/execute.c $(EXECUTION_DIR)/execution_utils.c \
						$(EXECUTION_DIR)/dupping_utils.c $(SIGNALS_DIR)/sigs_handler.c $(EXECUTION_DIR)/reserved_path.c

LIBFT       = libft/libft.a

all: $(NAME)

$(NAME): $(SRCS) $(LIBFT)
	@echo compiling minishell ::
	@$(CC) $(CFLAGS) $(SRCS) $(LIBFT) -lreadline -o $(NAME)

$(LIBFT):
	@echo making libft ::
	@make -C libft

clean:
	@echo cleaning libft objs ::
	@make clean -C libft

fclean:
	@echo cleaning everything ::
	@make fclean -C libft
	@rm -f $(NAME)

re: fclean all

run: re
	@make clean
	@clear
	@echo running minishell ::
	@./minishell

easy: re
	@echo easy maker ::
	@make clean
	@clear

easier: all clean
	@echo easier maker ::
	@clear

.PHONY: all clean fclean re easy run easier
