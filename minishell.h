/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ostouayr <ostouayr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 00:06:35 by ostouayr          #+#    #+#             */
/*   Updated: 2025/06/23 18:33:21 by ostouayr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# define TRUE 1
# define FALSE 0
# define EQUAL 0
# define SYN_ERR 2
# define FAILURE -1

# include <readline/readline.h>
# include <readline/history.h>
# include <signal.h>
# include "libft/libft.h"

typedef struct s_halfs
{
	t_tree	*left_half;
	t_tree	*right_half;
}	t_halfs;

void	ft_exiter(void);

void	b_pwd(char **args);
void	b_exit(char **args);
void	b_echo(char **args);
void	b_cd(char **args);
void	b_unset(char **args);
void	b_export(char **args);
void	b_env(char **args);
char	*get_env_value(char *key);
t_envp	*get_env_node(char *key);

//  this for parsing part

char	**advanced_split(char *str, char *charset);
char	*copy_word(char *str, char *charset, int status);
int		lentosep(char *str, char *charset);
int		count_words(char *str);
int		checksep(char c, char *charset);
void	creat_linked_list(t_cmdl **list, char **cmd_args, char *line);
void	recreat_linked_list(t_cmdl **cmds, char *line, char **cmd_args, int i);
int		check_syntax_error(t_cmdl **cmds, char *line);
char	**ft_split_with_quotes(char *s, char c);
char	**filler(char *s, char c, size_t word_len);
char	*copy_words(char *s, char c);
int		count_words_with_quotes(char *s, char c);
int		len_to_separator(char *s, char c);
int		check_for_unclosed_quote(char *str);
void	creat_env(char **envp);
int		check_is_operator(char *operator);
int		is_place(t_cmdl **cmds);
int		check_for_unclosed_quote(char *str);
char	*find_value(char *env);
int		len_to_dollar(char *str);
int		len_to_equal(char *envp);
char	*find_key(char *envp);
void	complete_split(char **result, char *str, char *charset);
char	*ft_strncpy(char *dest, char *src, int n);
int		check_closed_parentheses(t_cmdl **cmds);
int		check_redirections(char *content);
void	transform_linked_list(t_cmdl **cmds);
char	**join_array(char **cmd, char **options);
int		count_array_length(char **arr);
void	remove_quotes(t_cmdl **cmds);
char	**apply_remove_quotes(char **content);
char	*remove_and_copy(char *content);
int		count_new_size(char *str);
int		check_quotes(char **content);
int		search_for_dollar(char **content);
int		should_expand(char **content);
int		inside_single_quote(char *str, int i);
void	sorter(t_cmdl **cmdl);
int		creat_her_docs(t_cmdl **cmds);
int		open_her_doc(char *delimiter, int pid, int stat);
char	*creat_new_delimiter(char *delimiter);
int		count_len_after_remove_quotes(char *delimiter);
int		check_expand_inside(char *delimiter);
int		check_dollar_in(char *str);
char	*search_for_value(char *str);
char	*extract_key(char *str, int len);
int		count_key(char *str);
int		count_variable_len(char *str);
int		count_len_atfer_expand(char *str);
int		inside_single_quote(char *str, int i);
char	*expand_variable(char *str, t_envp *envlst);
void	expand_commands(t_cmdl **cmds, t_envp *envlst);
void	ft_put_message(int status, char *str);
char	*change_value_expand_here_doc(char *str);
void	expand_wildcard(t_cmdl **cmds);
int		find_astrict(char *str, char astrict);
void	complet_fill_split(char **s, char quote, char c);
int		count_new_len(char **arr, DIR *dir, int *status);
int		count_len_atfer_expand_here_doc(char *str);
void	unitialiaze_data(t_fill *data);
int		is_allspaces(char *str);
void	heredoce_promt(char *delimiter, char *new, int fd);
char	**check_for_spliting(char **content);
void	f_expand_commands(t_cmdl **cmds, t_envp *envlst);
char	**expand_values(char **str, t_envp *envlst);
char	*change_value_expand(char *str, t_envp *envlst);
char	**echeck_for_spliting(char **content);
int		inside_quotes(char *str, char astrict);
void	reserve_env(char *cwd);
void	transform_array(char **content);

// this for execution part

t_tree	*set_cmdl_in_tree(t_cmdl *cmdl);
int		execute(t_tree *tree, t_pid **pids);
void	update_env(char *arg);
char	*validate_cmd(char *cmd);
char	*get_absolute_path(char *path, char *cmd);
char	**creat_2d_env(t_envp *lst);
void	divide_by_pipe(t_tree *tree, t_cmdl **cmdl, t_cmdl *saver, int *found);
int		redirections(t_cmdl *cmdl, int is_exit);
int		execute_builtin(t_cmdl *cmdl, int is_exit);
int		appender(t_cmdl *cmdl, int is_exit);
int		truncater(t_cmdl *cmdl, int is_exit);
void	piping(t_tree *tree, t_pid **pids);
int		redirect(t_tree *tree);
int		handle_builtins(t_tree *tree, t_pid **pids);
char	*generate_file_name(void);
int		reader(t_cmdl *cmdl, int is_exit);
char	*use_reserved_path(int is_env_empty);
void	paths_line_handler(char **paths_line, char *cmd);

// signals

void	normal_handler(int sig);
void	heredoc_handler(int sig);

#endif
