# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: ostouayr <ostouayr@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/03/07 01:19:17 by ostouayr          #+#    #+#              #
#    Updated: 2025/03/07 03:16:48 by ostouayr         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

SRC_DIR = src
OBJ_DIR = obj
FILES = main.c

SOURCES = $(FILES:%=$(SRC_DIR)/%)
OBJECTS = $(FILES:%.c=$(OBJ_DIR)/%.o)

NAME = minishell
CC = cc
CFLAGS = -Wall -Wextra -Werror
RM = rm -rf
READLINE = -lreadline

all: $(NAME)

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(NAME): $(OBJECTS)
	$(CC) $(CFLAGS) $(OBJECTS) $(READLINE) -o $(NAME)

clean:
	$(RM) $(OBJ_DIR)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re
