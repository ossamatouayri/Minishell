// /* ************************************************************************** */
// /*                                                                            */
// /*                                                        :::      ::::::::   */
// /*   creat_here_doc.c                                   :+:      :+:    :+:   */
// /*                                                    +:+ +:+         +:+     */
// /*   By: ostouayr <ostouayr@student.42.fr>          +#+  +:+       +#+        */
// /*                                                +#+#+#+#+#+   +#+           */
// /*   Created: 2025/05/15 21:46:25 by ostouayr          #+#    #+#             */
// /*   Updated: 2025/05/15 22:06:31 by ostouayr         ###   ########.fr       */
// /*                                                                            */
// /* ************************************************************************** */

#include "../../minishell.h"

int check_expand_inside(char *delimiter)
{
	int i;

	i = 0;
	while (delimiter[i])
	{
		if (delimiter[i] == '\'' || delimiter[i] == '\"')
			return (0);
		i++;
	}
	return (1);
}

char *creat_new_delimiter(char *delimiter)
{
	int i;
	int j;
	char quote;
	int len;
	char *new;

	i = 0;
	j = 0;
	len = count_len_after_remove_quotes(delimiter);
	new = ft_malloc(len + 1);
	if (!new)
		return (NULL);
	while (delimiter[i])
	{
		if (delimiter[i] == '\'' || delimiter[i] == '\"')
		{
			quote = delimiter[i];
			i++;
		}
		while (delimiter[i] && delimiter[i] != quote)
			new[j++] = delimiter[i++];
		if (delimiter[i])
			i++;
	}
	new[j] = '\0';
	return (new);
}
int	open_her_doc(char *delimiter)
{
	int expand;
	char *new;
	char *line;
	char *line_ex;
	int fds[2];

	if (pipe(fds) < 0)
		return (printf("Error in pipe\n"), -1);
	expand = check_expand_inside(delimiter);
	new = creat_new_delimiter(delimiter);
	g_ob.mode = e_heredoc_mode;
	while (1)
	{
		line = readline("> ");
		if (!line || !ft_strcmp(line, new))
			break;
		if (!expand)
			ft_putendl_fd(line, fds[1]);
		else
		{
			line_ex = change_value_expand_here_doc(line);
			ft_putendl_fd(line_ex, fds[1]);
		}
		free(line);
	}
	g_ob.mode = e_normal_mode;
	close(fds[1]);
	return (fds[0]);
}

int count_len_atfer_expand_here_doc(char *str)
{
	int i;
	int len;
	int variable;

	i = 0;
	variable = 0;
	len = 0;
	while (str[i])
	{
		if (str[i] == '$' && str[i + 1] != '$')
		{
			variable = count_variable_len(str + i);
			len += variable;
			i += count_key(str + i + 1) + 1;
		}
		else
		{
			len++;
			i++;
		}
	}
	return (len);
}

char *change_value_expand_here_doc(char *str)
{
	int i;
	char *new;
	int len;
	int l;
	char *join;

	i = 0;
	len = count_len_atfer_expand_here_doc(str);
	new = ft_malloc(len + 1);
	if (!new)
		return (NULL);
	l = 0;
	while (str[i])
	{
		if (str[i] == '$'&& str[i + 1] != '$')
		{
			join = expand_variable(str + i);
			l += ft_strlen(join);
			if (!count_key(str + i + 1))
			{
				new[l] = str[i];
				l++;
			}
			else
			{
				ft_strlcat(new, join, len + 1);
			}
			i += count_key(str + i + 1) + 1;
		}
		else
		{
			new[l] = str[i];
			l++;
			i++;
		}
	}
	return (new);
}
void creat_her_docs(t_cmdl **cmds)
{
	t_cmdl *node;

	node  = *cmds;
	while (node)
	{
		if (node->token_type == e_heredoc)
			node->fd = open_her_doc(node->next->content[0]);
		node = node->next;
	}
}
