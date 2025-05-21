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

int count_new_len(char **arr, char *str)
{
	DIR *dir;
	int i;
	int count;
	struct dirent *entry;

	i = 0;
	count = 0;
	dir = opendir(".");
	if (dir != NULL)
	{
		while (arr[i])
		{
			if (ft_strchr(arr[i], '*'))
			{
				entry = readdir(dir);
				while(entry)
				{
					if (ft_strcmp_super(entry->d_name, str) == 1)
						count++;
					entry = readdir(dir);
				}
			}
			count++;
			i++;
		}
	}
	return (count);
}
void fill_array(char **new,char **arr, int len)
{
	int i;
	DIR *dir;
	struct dirent *entry;

	dir = opendir(".");
	if (dir != NULL)
	{
		i = 0;
		while (arr[i])
		{

		}

	}
}

char **creat_new_array(char **arr, char *str)
{
	int i;
	int len;
	char **new;

	len = count_new_len(arr, str);
	new = ft_malloc(len + 1);
	if (!new)
		return (NULL);
	i = 0;
	fill_array(new,arr, len);
	return (arr);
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
			if (ft_strchr(node->content[i], '*'))
			{
				node->content = creat_new_array(node->content, node->content[i]);
			}
			i++;
		}
		node = node->next;
	}
}
