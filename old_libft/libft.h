/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   libft.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blessed <blessed@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/22 09:31:44 by ostouayr          #+#    #+#             */
/*   Updated: 2025/03/08 17:27:24 by blessed          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LIBFT_H
# define LIBFT_H

# include <stdlib.h>
# include <unistd.h>

# define NOT_FOUND -1

typedef struct s_list
{
	char			**content;
	struct s_cmdl	*next;
}	t_list;

typedef struct s_cmdl
{
	char			**content;
	char			next_op;
	char			pre_op;
	struct s_cmdl	*next;
}	t_cmdl;

int		ft_isalpha(int c);
int		ft_isdigit(int c);
int		ft_isalnum(int c);
int		ft_isascii(int c);
int		ft_isprint(int c);
size_t	ft_strlen(const char *s);
void	*ft_memset(void *s, int c, size_t n);
void	ft_bzero(void *s, size_t n);
void	*ft_memcpy(void *dest, const void *src, size_t n);
void	*ft_memmove(void *dest, const void *src, size_t n);
size_t	ft_strlcpy(char *dst, const char *src, size_t size);
size_t	ft_strlcat(char *dst, const char *src, size_t size);
int		ft_toupper(int c);
int		ft_tolower(int c);
char	*ft_strchr(const char *s, int c);
char	*ft_strrchr(const char *s, int c);
int		ft_strncmp(const char *s1, const char *s2, size_t n);
void	*ft_memchr(const void *s, int c, size_t n);
int		ft_memcmp(const void *s1, const void *s2, size_t n);
char	*ft_strnstr(const char *haystack, const char *needle, size_t len);
int		ft_atoi(const char *str);
void	*ft_calloc(size_t nmemb, size_t size);
char	*ft_strdup(const char *s1);
char	*ft_substr(char const *s, unsigned int start, size_t len);
char	*ft_strjoin(char const *s1, char const *s2);
char	*ft_strtrim(char const *s1, char const *set);
char	**ft_split(char const *s, char c);
char	*ft_itoa(int n);
char	*ft_strmapi(char const *s, char (*f)(unsigned int, char));
void	ft_striteri(char *s, void (*f)(unsigned int, char*));
void	ft_putchar_fd(char c, int fd);
void	ft_putstr_fd(char *s, int fd);
void	ft_putendl_fd(char *s, int fd);
void	ft_putnbr_fd(int n, int fd);
void	ft_free_matrix(char **matrix);

t_cmdl	*ft_lstnew(char **content, char pre_op, char next_op);
void	ft_lstadd_front(t_cmdl **lst, t_cmdl *new);
int		ft_lstsize(t_cmdl *lst);
t_cmdl	*ft_lstlast(t_cmdl *lst);
void	ft_lstadd_back(t_cmdl **lst, t_cmdl *new);
void	ft_lstdelone(t_cmdl *lst, void (*del)(void *));
void	ft_lstclear(t_cmdl **lst, void (*del)(void *));
void	ft_lstiter(t_cmdl *lst, void (*f)(void *));
t_cmdl	*ft_lstmap(t_cmdl *lst, void *(*f)(void *), void (*del)(void *));

#endif
