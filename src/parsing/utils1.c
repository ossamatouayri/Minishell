/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils1.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ostouayr <ostouayr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/14 18:05:46 by ostouayr          #+#    #+#             */
/*   Updated: 2025/05/06 18:58:37 by ostouayr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

// void	handdle_builtins(char **cmd_args)
// {
// 	if (ft_strncmp(cmd_args[0], "pwd", 4) == EQUAL)
// 		b_pwd();
// 	if (ft_strncmp(cmd_args[0], "exit", 5) == EQUAL)
// 	{
// 		if (cmd_args[1] != NULL)
// 			b_exit(TRUE, ft_atoi(cmd_args[1]));
// 		else
// 			b_exit(FALSE, 0);
// 	}
// }

void creat_linked_list(t_cmdl **cmds, char **cmd_args, char *line)
{
	int i;
	char **arr;
	t_cmdl *node;
	int len;

	i = 0;
	len = count_words(line ,"&|<>()");
	while (i < len)
	{
		arr = ft_split_with_quotes(cmd_args[i], ' ');
		if (*arr)
		{
			node = ft_lstnew(arr);
			ft_lstadd_back(cmds, node);
		}
		i++;
	}
}
int check_redirections(char *content)
{
	if (!content)
		return (0);
	if (!ft_strncmp(content, ">", 2) || !ft_strncmp(content, ">>", 3) ||
		!ft_strncmp(content, "<", 2) || !ft_strncmp(content, "<<", 3))
		return (1);
	return (0);
}
char *ft_join_all(char **arr)
{
	int i;
	char *join;

	i = 0;
	while (arr[i])
	{
		join = ft_strjoin(join, arr[i]);
		if (arr[i + 1])
			join = ft_strjoin(join " ");
		i++;
	}
	return (join);
}
void search_command_components(char **cmds)
{
	int i;

	i = 0;
	while (cmds[i])
	{
		if (check_redirections(cmds[i]))
		{
			
		}
	}
}
void recreat_linked_list(t_cmdl **cmds,char *line,  char **cmd_args)
{
	int i;
	char **arr;
	char *join_all;
	t_cmdl *node;
	t_cmdl *tmp;
	int len;

	i = 0;
	ft_lstclear(cmds, ft_free_matrix); // shall be removed and replaced by cmds = NULL
	len = count_words(line , "&|<>()");
	while (i < len)
	{
		arr = ft_split_with_quotes(cmd_args[i], ' ');
		if (*arr)
		{
			if (i && check_redirections(cmd_args[i - 1]))
				node = ft_lstnew_newlst(arr + 1, cmd_args[i]);
			else
				node = ft_lstnew_newlst(arr, ".");
			if (check_redirections(*arr))
			{
				arr = ft_split_with_quotes(cmd_args[i + 1], ' ');
				tmp = ft_lstnew_newlst(arr, cmd_args[i]);
				ft_lstadd_back(&node, tmp);
			}
			ft_lstadd_back(cmds, node);
		}
		i++;
	}
}
int is_valid_place_last(char *operator)
{
	if (ft_strncmp(operator, "&&", 2) && ft_strncmp(operator, "||", 2) \
	&& ft_strncmp(operator, "|", 1) && ft_strncmp(operator, "&", 1)
	&& ft_strncmp(operator, ">", 1) && ft_strncmp(operator, ">>", 1)
	&& ft_strncmp(operator, "<", 1) && ft_strncmp(operator, "<<", 1))
		return (1);
	return (0);
}

int	is_valid_place_first(char *operator)
{
	if (ft_strncmp(operator, "&&", 2) && ft_strncmp(operator, "||", 2) \
	&& ft_strncmp(operator, "|", 1) && ft_strncmp(operator, "&", 1))
		return (1);
	return (0);
}
int	is_place(t_cmdl **cmds)
{
	t_cmdl *node;

	node = *cmds;
	if (!is_valid_place_first(node->content[0]))
		return (printf("syntax error near unexpected token `%s'\n", node->content[0]), 0);
	while (node)
	{
		if (node->next != NULL)
		{
			if (!is_valid_place_last(node->content[0]) && !is_valid_place_first(node->next->content[0]))
			{
				return (printf("syntax error near unexpected token `%s'\n", node->content[0]), 0);
			}
			else if (!is_valid_place_last(node->content[0]) && !is_valid_place_last(node->next->content[0]))
			{
				return (printf("syntax error near unexpected token `%s'\n", node->content[0]), 0);
			}
		}
		else if (node->next == NULL)
		{
			if (!is_valid_place_last(node->content[0]))
				return (printf("syntax error near unexpected token `%s'\n", node->content[0]), 0);
		}
		node = node->next;
	}
	return (1);
}
int check_closed_parentheses(t_cmdl **cmds)
{
	int check;
	t_cmdl *node;

	node = *cmds;
	check  = 0;
	while (node)
	{
		if (!ft_strncmp(node->content[0], "(", 2))
			check++;
		else if (!ft_strncmp(node->content[0], ")", 2) && check)
			check--;
		else if (!ft_strncmp(node->content[0], ")", 2) && !check)
			return (ft_putstr_fd("syntax error near unexpected token `)'\n", 2), 0);
		node = node->next;
	}
	if (check)
		return (ft_putstr_fd("syntax error near unexpected token `('\n", 2), 0);
	return (1);
}
int check_is_operator(char *operator)
{
	if (ft_strncmp(operator, "&&", 2) && ft_strncmp(operator, "||", 2) \
	&& ft_strncmp(operator, "|", 1) && ft_strncmp(operator, "&", 1)
	&& ft_strncmp(operator, ">", 1) && ft_strncmp(operator, ">>", 1)
	&& ft_strncmp(operator, "<", 1) && ft_strncmp(operator, "<<", 1))
		return (1);
	return (0);
}
int check_syntax_inside_parentheses(t_cmdl **cmds)
{
	t_cmdl *node;

	node = *cmds;
	while (node)
	{
		if (node->next)
		{
			if (!ft_strncmp(node->content[0], "(", 1) && !check_is_operator(node->next->content[0]) && \
				ft_strncmp(node->next->content[0], "(", 1))
				return (printf("syntax error near unexpected token `%s'\n", node->next->content[0]), 0);
			else if (!check_is_operator(node->content[0]) && !ft_strncmp(node->next->content[0], ")", 1))
				return (printf("syntax error near unexpected token `%s'\n", node->next->content[0]), 0);
			else if (!ft_strncmp(node->content[0], "(", 1) && !ft_strncmp(node->next->content[0], ")", 1))
				return (printf("syntax error near unexpected token `%s'\n", node->next->content[0]), 0);
			else if (!ft_strncmp(node->content[0], ")", 1) && check_is_operator(node->next->content[0]) &&\
				 ft_strncmp(node->next->content[0], ")", 1))
				return (printf("syntax error near unexpected token `%s'\n", node->next->content[0]), 0);
			else if (check_is_operator(node->content[0]) && !ft_strncmp(node->next->content[0], "(", 1) && \
				ft_strncmp(node->content[0], "(", 1))
				return (printf("syntax error near unexpected token `%s'\n", node->content[0]), 0);
		}
		node = node->next;
	}
	return (1);
}

int check_syntax_error(t_cmdl **cmds, char *line)
{
	if(!check_for_unclosed_quote(line))
		return (0);
	else if (!is_place(cmds))
		return (0);
	else if (!check_syntax_inside_parentheses(cmds))
		return (0);
	else if (!check_closed_parentheses(cmds))
		return (0);
	return (1);
}
int check_for_unclosed_quote(char *str)
{
	int i;
	char quote;

	i = 0;
	while (str[i] != '\0')
	{
		if (str[i] == '"' || str[i] == '\'')
		{
			quote = str[i];
			i++;
			while (str[i] && str[i] != quote)
				i++;
			if(str[i] != quote)
				return (printf("syntax error near unexpected token `%c'\n", quote), 0);
		}
		i++;
	}
	return (1);
}
int len_to_equal(char *envp)
{
	int i;

	i = 0;
	while (envp[i] && envp[i] != '=')
		i++;
	return (i);
}
char *find_key(char *envp)
{
	int i;
	int len;
	char *key;

	i = 0;
	len  = len_to_equal(envp);
	key = malloc(len + 1);
	if (!key)
		return (NULL);
	while (i < len)
	{
		key[i] = envp[i];
		i++;
	}
	key[i] = '\0';
	return (key);
}

char *find_value(char *env)
{
	int i;
	char *value;
	int len;

	i = 0;
	env = env + len_to_equal(env);
	if (*env && *env == '=')
		env = env + 1;
	len = ft_strlen(env);
	value = malloc(len + 1);
	if (!value)
		return (NULL);
	while (i < len)
	{
		value[i] = env[i];
		i++;
	}
	value[i] = '\0';
	return (value);
}

void creat_env(char **envp, t_envp **list_envs)
{
	int i;
	t_envp *node;
	char *key;
	char *value;

	i = 0;
	while (envp[i])
	{
		key = find_key(envp[i]);
		value = find_value(envp[i]);
		node = ft_lstnew_env(key, value);
		ft_lstadd_back_env(list_envs, node);
		i++;
	}
}
int check_expand(char **content)
{
	int i;
	int j;

	i = 1;
	while (content[i])
	{
		j = 0;
		while (content[i][j])
		{
			if (content[i][j] == '$')
				return (1);
			j++;
		}
		i++;
	}
	return (0);
}

int len_to_dollar(char *str)
{
	int i;

	i = 0;
	while (str[i])
	{
		if (str[i] == '$')
			return (i);
		i++;
	}
	return (i);
}
char	*ft_strncpy(char *dest, char *src, unsigned int n)
{
	unsigned int	i;

	i = 0;
	while (i < n && src[i] != '\0')
	{
		dest[i] = src[i];
		i++;
	}
	while (i < n)
	{
		dest[i] = '\0';
		i++;
	}
	return (dest);
}
void expand_values(char **content)
{
	int i;
	int len;
	char *join;

	i = 1;
	while (content[i])
	{
		len = len_to_dollar(content[i]);
		join = malloc(len);
		ft_strncpy(join, content[i], len);
		i++;
	}
}

void expands_commands(t_cmdl **cmds)
{
	t_cmdl *node;

	node = *cmds;
	while (node)
	{
		if (!ft_strncmp(node->content[0], "<<", 3))
			node = node->next;
		else if (check_expand(node->content))
		{
			expand_values(node->content);
		}
		node = node->next;
	}
}
