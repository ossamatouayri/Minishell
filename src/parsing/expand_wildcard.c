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

int	find_astrict(char *str, char astrict)
{
	int	i;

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

void	fill_array(char **new, char **arr, t_fill *data)
{
	struct dirent	*entry;

	while (arr[++data->i])
	{
		data->status = 1;
		if (find_astrict(arr[data->i], '*'))
		{
			entry = readdir(data->dir);
			while (entry)
			{
				if (ft_strcmp_super(arr[data->i], entry->d_name) == 0)
				{
					new[data->len++] = ft_strdup(entry->d_name);
					data->status = 0;
				}
				entry = readdir(data->dir);
			}
			if (data->status == 1)
				new[data->len++] = arr[data->i];
			closedir(data->dir);
			data->dir = opendir(".");
		}
		else
			new[data->len++] = arr[data->i];
	}
}

char	**creat_new_array(char **arr)
{
	int		len;
	char	**new;
	int		status;
	DIR		*dir;
	t_fill	*data;

	data = ft_malloc(sizeof(t_fill), 0);
	if (!data)
		return (NULL);
	status = 1;
	dir = opendir(".");
	len = count_new_len(arr, dir, &status);
	new = ft_malloc((len + 1) * sizeof(char *), 0);
	if (!new)
		return (NULL);
	unitialiaze_data(data);
	fill_array(new, arr, data);
	closedir(data->dir);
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
		while (str[i] && str[i] != quote && (quote == '\'' || quote == '\"'))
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
		if (!node->content)
			return ;
		while (node->content[i])
		{
			if (find_astrict(node->content[i], '*')
				&& !inside_quotes(node->content[i], '*'))
			{
				node->content = apply_remove_quotes(node->content);
				node->content = creat_new_array(node->content);
				break ;
			}
			i++;
		}
		node = node->next;
	}
}
