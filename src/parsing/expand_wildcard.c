/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_wildcard.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ostouayr <ostouayr@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/18 17:16:36 by ostouayr          #+#    #+#             */
/*   Updated: 2025/05/18 17:16:36 by ostouayr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void	complete_count_len(int *status, int *count, DIR **dir)
{
	if (*status == 1)
	{
		*count = *count + 1;
	}
	closedir(*dir);
	*dir = opendir(".");
}

int count_new_len(char **arr, DIR *dir, int *status)
{
	int i;
	int count;
	struct dirent *entry;

	i = -1;
	count = 0;
	while (arr[++i])
	{
		*status = 1;
		if (find_astrict(arr[i], '*'))
		{
			while((entry = readdir(dir)))
			{
				if (ft_strcmp_super(arr[i], entry->d_name) == 0)
				{
					count++;
					*status = 0;
				}
			}
			complete_count_len(status, &count, &dir);
		}
		else
			count++;
	}
	return (count);
}

int find_astrict(char *str, char astrict)
{
	int i;

	i = 0;
	if (!str)
		return (0);
	while (str[i])
	{
		if (str[i] == astrict)
			return (1);
		i++;
	}
	return (0);
}

void fill_array(char **new,char **arr, int len, int *status)
{
	int				i;
	struct dirent	*entry;
	DIR				*dir;

	i = -1;
	while (arr[++i] && (dir = opendir(".")))
	{
		*status = 1;
		if (find_astrict(arr[i], '*'))
		{
			while ((entry = readdir(dir)))
			{
				if (ft_strcmp_super(arr[i], entry->d_name) == 0)
				{
					new[len++] = ft_strdup(entry->d_name);
					*status = 0;
				}
			}
			if (*status == 1)
				new[len++] = arr[i];
			closedir(dir);
		}
		else
			new[len++] = arr[i];
	}
}

char	**creat_new_array(char **arr)
{
	int		len;
	char	**new;
	int		status;
	DIR		*dir;

	status = 1;
	dir = opendir(".");
	len = count_new_len(arr, dir, &status);
	new = ft_malloc((len + 1) * sizeof(char *));
	if (!new)
		return (NULL);
	len = 0;
	status = 1;
	fill_array(new,arr, len, &status);
	return (new);
}

int	inside_quotes(char *str, char astrict)
{
	int		i;
	char	quote;

	i = 0;
	while (str[i])
	{
		quote = '\0';
		if (str[i] == '\'' || str[i] == '\"')
		{
			quote = str[i];
			i++;
		}
		while (str[i]  && str[i] != quote  && (quote == '\'' || quote == '\"'))
		{
			if (str[i] == astrict)
				return (1);
			i++;
		}
		if (str[i])
			i++;
	}
	return (0);
}

void	expand_wildcard(t_cmdl **cmds)
{
	t_cmdl	*node;
	int		i;

	node = *cmds;
	while (node)
	{
		i = 0;
		while (node->content[i])
		{
			if (find_astrict(node->content[i], '*')
				&& !inside_quotes(node->content[i], '*'))
			{
				node->content = apply_remove_quotes(node->content);
				node->content = creat_new_array(node->content);
				break;
			}
			i++;
		}
		node = node->next;
	}
}
