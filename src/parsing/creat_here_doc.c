/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   creat_here_doc.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aabouriz <aabouriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/15 21:46:25 by ostouayr          #+#    #+#             */
/*   Updated: 2025/06/24 13:46:03 by aabouriz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

char	*creat_new_delimiter(char *delimiter)
{
	int		i;
	int		j;
	char	quote;
	int		len;
	char	*new;

	i = 0;
	j = 0;
	len = count_len_after_remove_quotes(delimiter);
	new = ft_malloc(len + 1, 0);
	quote = '\0';
	if (!new)
		return (NULL);
	while (delimiter[i])
	{
		if (delimiter[i] == '\'' || delimiter[i] == '\"')
			quote = delimiter[i++];
		while (delimiter[i] && delimiter[i] != quote && \
		!(quote == '\0' && (delimiter[i] == '\'' || delimiter[i] == '\"')))
			new[j++] = delimiter[i++];
		if (delimiter[i] && \
		!(quote == '\0' && (delimiter[i] == '\'' || delimiter[i] == '\"')))
			i++;
	}
	return (new);
}

int	open_her_doc(char *delimiter, int pid, int stat)
{
	char	*new;
	int		fd;
	char	*file_name;

	file_name = generate_file_name();
	fd = open(file_name, O_RDWR | O_CREAT | O_EXCL, 0600);
	if (fd == -1)
		return (-1);
	new = creat_new_delimiter(delimiter);
	pid = fork();
	if (pid == 0)
	{
		signal(SIGINT, heredoc_handler);
		rl_clear_history();
		heredoce_promt(delimiter, new, fd);
	}
	signal(SIGINT, SIG_IGN);
	waitpid(pid, &stat, 0);
	g_exit_statu = WEXITSTATUS(stat);
	signal(SIGINT, normal_handler);
	close(fd);
	fd = open(file_name, O_RDWR);
	unlink (file_name);
	return (fd);
}

char	*complet_change_value_here_doc(int len, char *str, int *i, char *new)
{
	char	*join;
	int		l;

	l = 0;
	while (str[*i])
	{
		if (str[*i] == '$' && str[*i + 1] != '$')
		{
			join = expand_variable(str + *i, *ft_env(NULL, 0));
			l += ft_strlen(join);
			if (!count_key(str + *i + 1))
				new[l++] = str[*i];
			else
				ft_strlcat(new, join, len + 1);
			*i = *i + count_key(str + *i + 1) + 1;
		}
		else
		{
			new[l] = str[*i];
			l++;
			*i = *i + 1;
		}
	}
	return (new);
}

char	*change_value_expand_here_doc(char *str)
{
	char	*new;
	int		len;
	int		i;

	i = 0;
	len = count_len_atfer_expand_here_doc(str);
	new = ft_malloc(len + 1, 0);
	if (!new)
		return (NULL);
	new = complet_change_value_here_doc(len, str, &i, new);
	return (new);
}

int	creat_her_docs(t_cmdl **cmds)
{
	t_cmdl	*node;
	int		pid;
	int		stat;

	node = *cmds;
	pid = 0;
	stat = 0;
	while (node)
	{
		if (node->token_type == e_heredoc)
		{
			node->fd = open_her_doc(node->next->content[0], pid, stat);
			if (node->fd == -1)
			{
				ft_cerror ("heredoce: ", "invalid tmp file", 1, 0);
				return (-1);
			}
			if (g_exit_statu == 130)
				return (-1);
		}
		node = node->next;
	}
	return (0);
}
