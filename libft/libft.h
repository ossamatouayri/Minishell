/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   libft.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ostouayr <ostouayr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/22 17:13:00 by aabouriz          #+#    #+#             */
/*   Updated: 2025/06/19 18:01:33 by ostouayr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LIBFT_H
# define LIBFT_H
# include <unistd.h>
# include <stdlib.h>
# include <stdio.h>
# include <fcntl.h>
# include <string.h>
# include <dirent.h>
# include <sys/wait.h>
# include <sys/stat.h>
# include <signal.h>
# include <errno.h>

# define NOT_FOUND -1

typedef enum e_type
{
	e_or,
	e_and,
	e_pipe,
	e_redirect,
	e_file,
	e_delemeter,
	e_open,
	e_close,
	e_builtin,
	e_cmd
}	t_type;

typedef enum e_builtin_type
{
	e_echo,
	e_exit,
	e_pwd,
	e_cd,
	e_env,
	e_unset,
	e_export
}	t_builtin_type;

typedef enum s_token_type
{
	e_in,
	e_out,
	e_appand,
	e_filein,
	e_fileout,
	e_fileapp,
	e_heredoc,
	e_cmd_args
}	t_token_type;

typedef struct s_cmdl
{
	char			**content;
	t_type			type;
	int				fd;
	t_token_type	token_type;
	t_builtin_type	builtin_type;
	int				pipe_option;
	struct s_cmdl	*next;
}	t_cmdl;

typedef struct s_ex_tree
{
	t_cmdl				*cmdl;
	struct s_ex_tree	*left;
	struct s_ex_tree	*right;
}	t_tree;

typedef struct s_envp
{
	char			*key;
	char			*value;
	struct s_envp	*next;
}	t_envp;

typedef struct s_pid
{
	int				pid;
	struct s_pid	*next;
}	t_pid;

typedef struct s_heap
{
	void			*ptr;
	struct s_heap	*next;
}	t_heap;

typedef struct s_mini
{
	t_envp	*envlst;
	t_heap	*heap;
}	t_mini;

typedef struct s_fill
{
	DIR	*dir;
	int	i;
	int	status;
	int	len;
}	t_fill;

typedef struct s_promt_vars
{
	t_cmdl	*cmds;
	char	*line;
	t_tree	*tree;
	char	**cmd_args;
}	t_promt_vars;

extern int	g_exit_statu;

int		ft_isalpha(int c);
int		ft_isdigit(int c);
int		ft_isalnum(int c);
int		ft_isascii(int c);
int		ft_isprint(int c);
int		ft_strlen(const char *str);
void	*ft_memset(void *b, int c, size_t len);
void	ft_bzero(void *s, size_t n);
void	*ft_memcpy(void *dst, const void *src, size_t n);
void	*ft_memmove(void *dst, const void *src, size_t len);
size_t	ft_strlcpy(char *dst, const char *src, size_t size);
size_t	ft_strlcat(char *dst, const char *src, size_t size);
int		ft_toupper(int c);
int		ft_tolower(int c);
char	*ft_strchr(const char *s, int c);
char	*ft_strrchr(const char *s, int c);
int		ft_strncmp(const char *s1, const char *s2, size_t n);
void	*ft_memchr(const void *s, int c, size_t n);
int		ft_memcmp(const void *s1, const void *s2, size_t n);
char	*ft_strnstr(const char *big, const char *little, size_t len);
int		ft_atoi(const char *str);
void	*ft_calloc(size_t nmemb, size_t size);
char	*ft_strdup(const char *s1);
char	*ft_strdupm(const char *s1);
char	*ft_strndupm(const char *s1, size_t len);
char	*ft_substr(const char *s, unsigned int start, size_t len);
char	*ft_strjoin(char const *s1, char const *s2);
char	*ft_strtrim(const char *s1, char const *set);
char	**ft_split(char *s, char c);
char	*ft_itoa(int n);
char	*ft_strmapi(char const *s, char (*f)(unsigned int, char));
void	ft_striteri(char *s, void (*f)(unsigned int, char *));
void	ft_putchar_fd(char c, int fd);
void	ft_putstr_fd(char *s, int fd);
void	ft_putendl_fd(char *s, int fd);
void	ft_putnbr_fd(int n, int fd);
void	ft_free_matrix(char **matrix);
char	*ft_strjoinm(char const *s1, char const *s2);
int		ft_strcmp(const char *s1, const char *s2);

t_cmdl	*ft_lstnew_newlst(char **content, char *type);
t_envp	*ft_lstlast_env(t_envp *lst);
void	ft_lstclear_env(t_envp **lst);
void	ft_lstadd_back_env(t_envp **lst, t_envp *new);
t_envp	**ft_env(t_envp *new, int is_clear);
t_envp	*ft_lstnew_env(char *key, char *value);
void	complet_lstnew_lst(t_cmdl **new, char **content, char *type);
void	ft_lstdelone_env(t_envp *lst);
t_cmdl	*ft_lstnew(char **content);
void	ft_lstadd_front(t_cmdl **lst, t_cmdl *new);
int		ft_lstsize(t_cmdl *lst);
t_cmdl	*ft_lstlast(t_cmdl *lst);
void	ft_lstadd_back(t_cmdl **lst, t_cmdl *new);
void	ft_lstdelone(t_cmdl *lst, void (*del)(char **));
void	ft_lstclear(t_cmdl **lst, void (*del)(char **));
void	ft_lstiter(t_cmdl *lst, void (*f)(void *));
t_cmdl	*ft_lstmap(t_cmdl *lst, void *(*f)(void *), void (*del)(char **));
int		ft_lstsize_env(t_envp *lst);
size_t	ft_strlento(const char *s, char to);
int		ft_str_isalnum(char *s, int len);
char	*ft_strndup(const char *s1, size_t len);
void	ft_error(char *error, int statu, int is_exit);
void	ft_perror(char *error, int statu, int is_exit);
void	ft_cerror(char *word, char *error, int statu, int is_exit);
t_pid	*ft_lstnew_pid(int pid);
t_pid	*ft_lstlast_pid(t_pid *lst);
void	ft_lstadd_back_pid(t_pid **lst, t_pid *new);
void	ft_lstwait_pid(t_pid *lst);
t_heap	*ft_lstnew_heap(void *ptr);
t_heap	*ft_lstlast_heap(t_heap *lst);
void	ft_lstdelone_heap(t_heap *lst);
void	ft_lstclear_heap(t_heap **lst);
void	ft_lstadd_back_heap(t_heap **lst, t_heap *new);
void	*ft_malloc(size_t size, int is_clear);
void	ft_free(void **ptr);
t_tree	*ft_lstnew_tree(t_cmdl *node_cmdl);
size_t	ft_strlenuntil(const char *s, char to);
int		ft_strcmp_super(char *s1, char *s2);
int		ft_number_len(int n);
int		ft_matrixlen(void *arr);
char	**ft_export_split(char *s, char c);

#endif
