SRC_FILES_C = ft_isalpha.c ft_isdigit.c ft_isalnum.c ft_isascii.c ft_isprint.c \
		ft_strlen.c ft_toupper.c ft_tolower.c ft_bzero.c ft_strncmp.c \
		ft_memset.c ft_memchr.c ft_memcpy.c ft_strchr.c ft_strlento.c\
		ft_strnstr.c ft_strlcpy.c ft_strlcat.c ft_memcmp.c ft_strrchr.c \
		ft_memmove.c ft_atoi.c ft_str_isalnum.c ft_strcmp.c \
		ft_calloc.c ft_strdup.c ft_strdupm.c ft_strndupm.c ft_strndup.c \
		ft_substr.c ft_strjoin.c ft_strjoinm.c ft_strtrim.c ft_split.c ft_itoa.c \
		ft_strmapi.c ft_striteri.c ft_putchar_fd.c ft_putstr_fd.c \
		ft_putendl_fd.c ft_putnbr_fd.c ft_free_matrix.c ft_error.c ft_perror.c \
		ft_lstnew_bonus.c ft_lstadd_front_bonus.c ft_lstsize_bonus.c \
		ft_lstlast_bonus.c ft_lstdelone_bonus.c ft_lstclear_bonus.c \
		ft_lstiter_bonus.c ft_lstmap_bonus.c ft_lstadd_back_bonus.c \
		ft_lstadd_back_env.c ft_lstlast_env.c ft_lstnew_env.c ft_lstdelone_env.c \
		ft_lstclear_env.c ft_lstnew_newlst.c ft_lstnew_pid.c ft_lstlast_pid.c \
		ft_lstadd_back_pid.c ft_lstwait_pid.c ft_lstsize_env.c \
		ft_cerror.c ft_lstnew_heap.c ft_lstlast_heap.c \
		ft_lstadd_back_heap.c ft_lstclear_heap.c ft_lstdelone_heap.c \
		ft_malloc.c ft_free.c ft_lstnew_tree.c ft_strlenuntil.c ft_strcmp_super.c \
		ft_env.c ft_matrixlen.c ft_export_split.c

OBJF = $(SRC_FILES_C:.c=.o)

OBJBF = $(BONUS_FILES_C:.c=.o)

CC = cc

CFLAGS = -Wall -Wextra -Werror #-fsanitize=address -g3

RM = rm -f

NAME = libft.a

all: $(NAME)

$(NAME): $(OBJF)
	@ar rcs $(NAME) $(OBJF)

%.o:%.c libft.h
	@$(CC) $(CFLAGS) -c $< -o $@

clean:
	@$(RM) $(OBJBF) $(OBJF)

fclean: clean
	@$(RM) $(NAME)

re: fclean all

easy: re
	@make clean
	@clear

.PHONY: all bonus clean fclean re
