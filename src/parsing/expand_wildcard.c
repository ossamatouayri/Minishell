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

int count_new_len(char **arr)
{
	DIR *dir;
	int i;
	int status;
	int count;
	struct dirent *entry;

	i = 0;
	count = 0;
	dir = opendir(".");
	if (dir != NULL)
	{
		while (arr[i])
		{
			status = 1;
			if (find_astrict(arr[i], '*'))
			{
				entry = readdir(dir);
				while(entry)
				{
					if (ft_strcmp_super(arr[i], entry->d_name) == 0)
					{
						count++;
						status = 0;
					}
					entry = readdir(dir);
				}
				if (status == 1)
					count++;
				closedir(dir);
				dir = opendir(".");
			}
			else
				count++;
			i++;
		}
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

void fill_array(char **new,char **arr)
{
	int i;
	DIR *dir;
	int status;
	int len;
	struct dirent *entry;

	dir = opendir(".");
	len = 0;
	if (dir != NULL)
	{
		i = 0;
		while (arr[i])
		{
			status = 1;
			if (find_astrict(arr[i], '*'))
			{
				entry = readdir(dir);
				while (entry)
				{
					if (ft_strcmp_super(arr[i], entry->d_name) == 0)
					{
						new[len++] = ft_strdup(entry->d_name);
						status = 0;
					}
					entry = readdir(dir);
				}
				if (status == 1)
					new[len++] = arr[i];
				closedir(dir);
				dir = opendir(".");
			}
			else
				new[len++] = arr[i];
			i++;
		}
	}
}

char **creat_new_array(char **arr)
{
	int len;
	char **new;

	len = count_new_len(arr);
	new = ft_malloc((len + 1) * sizeof(char *));
	if (!new)
		return (NULL);
	fill_array(new,arr);
	return (new);
}

int inside_quotes(char *str, char astrict)
{
	int i;
	char quote;

	i = 0;
	while (str[i])
	{
		if (str[i] == '\'' || str[i] == '\"')
		{
			quote = str[i];
			i++;
		}
		while(str[i]  && str[i] != quote  && (quote == '\'' || quote == '\"'))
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
	t_cmdl *node;
	int i;
	// t_cmdl *tmp;

	node = *cmds;
	while (node)
	{
		i = 0;
		while (node->content[i])
		{
			if (find_astrict(node->content[i], '*') && !inside_quotes(node->content[i], '*'))
			{
				node->content = apply_remove_quotes(node->content);
				// i = 0;
				// while (node->content[i])
				// {
				// 	printf("%s\n", node->content[i]);
				// 	i++;
				// }
				node->content = creat_new_array(node->content);
				break;
			}
			i++;
		}
		node = node->next;
	}
}
