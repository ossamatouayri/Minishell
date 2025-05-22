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
					printf("str :%s name:%s\n", str, entry->d_name);
					if (ft_strcmp_super(str, entry->d_name) == 0)
					{
						printf("hseb\n");
						count++;
					}
					entry = readdir(dir);
				}
			}
			else
			count++;
			i++;
		}
	}
	return (count);
}
void fill_array(char **new,char **arr)
{
	int i;
	DIR *dir;
	int j;
	struct dirent *entry;

	dir = opendir(".");
	j = 0;
	if (dir != NULL)
	{
		i = 0;
		while (arr[i])
		{
			if (ft_strchr(arr[i], '*'))
			{
				entry = readdir(dir);
				while (entry)
				{
					if (ft_strcmp_super(entry->d_name, arr[i]) == 0)
						new[j + i] = entry->d_name;
					entry = readdir(dir);
					j++;
				}
			}
			new[i + j] = arr[i];
			i++;
		}
	}
}

char **creat_new_array(char **arr, char *str)
{
	// int i;
	int len;
	char **new;

	len = count_new_len(arr, str);
	printf("%d\n", len);
	new = ft_malloc(len + 1);
	if (!new)
		return (NULL);
	// i = 0;
	// fill_array(new,arr, len);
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
