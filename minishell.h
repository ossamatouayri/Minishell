/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aabouriz <aabouriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 00:06:35 by ostouayr          #+#    #+#             */
/*   Updated: 2025/05/08 21:03:33 by aabouriz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# define TRUE 1
# define FALSE 0
# define EQUAL 0

# include <readline/readline.h>
# include <readline/history.h>
# include "libft/libft.h"

void	b_pwd(char **args);
void	b_exit(char **args);
void	b_echo(char **args);
void	b_cd(char **args);
void	b_unset(char **args);
void	b_export(char **args);
void	b_env(char **args);
char	*get_env_value(char *key);
t_envp	*get_env_node(char *key);

typedef struct s_global_ob
{
	t_envp *list_envs;
	int		exit_statu;

}	t_global_ob;

extern t_global_ob	global_ob; // to be understood

//  this for parsing part

void	ft_check_operator(char **cmd_args, int i, char *line);
char	**advanced_split(char *str, char *charset);
char	*copy_word(char *str, char *charset, int status);
int		lentosep(char *str, char *charset);
int		count_words(char *str, char *charset);
int		checksep(char c, char *charset);
void	creat_linked_list(t_cmdl **list,char **cmd_args,  char *line);
void	recreat_linked_list(t_cmdl **cmds, char *line, char **cmd_args);
int		check_syntax_error(t_cmdl **cmds, char *line);
char	**ft_split_with_quotes(char const *s, char c);
char	**filler(char const *s, char c, size_t word_len);
void	free_strings(char **strings, size_t i);
char	*copy_words(char *s, char c);
int		count_words_with_quotes(char *s, char c);
int		len_to_separator(char *s, char c);
int		check_for_unclosed_quote(char *str);
void	creat_env(char **envp, t_envp **list_envs);
int		check_expand(char **content);
void	expands_commands(t_cmdl **cmds);

// this for execution part

t_ex_tree	*set_cmdl_in_tree(t_cmdl *cmdl);
int			execute(t_ex_tree *tree);
void		update_env(char *arg);
char		*validate_cmd(char *cmd);
char		*get_absolute_path(char *path, char *cmd);
char		**creat_2d_env(t_envp *lst);

#endif
