/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wildcard_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ostouayr <ostouayr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/24 17:42:09 by ostouayr          #+#    #+#             */
/*   Updated: 2025/06/19 18:02:27 by ostouayr         ###   ########.fr       */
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

int	complet_count_len_wildcard(char **arr, int *i, DIR *dir, int *count)
{
	int				status;
	struct dirent	*entry;

	status = 1;
	entry = readdir(dir);
	while (entry)
	{
		if (ft_strcmp_super(arr[*i], entry->d_name) == 0)
		{
			*count = *count + 1;
			status = 0;
		}
		entry = readdir(dir);
	}
	return (status);
}

int	count_new_len(char **arr, DIR *dir, int *status)
{
	int				i;
	int				count;

	i = -1;
	count = 0;
	while (arr[++i])
	{
		*status = 1;
		if (find_astrict(arr[i], '*'))
		{
			if (!complet_count_len_wildcard(arr, &i, dir, &count))
				*status = 0;
			complete_count_len(status, &count, &dir);
		}
		else
			count++;
	}
	closedir(dir);
	return (count);
}

void	unitialiaze_data(t_fill *data)
{
	data->dir = opendir(".");
	data->i = -1;
	data->status = 1;
	data->len = 0;
}

char	**check_for_spliting(char **content)
{
	int		i;
	char	**tmp;
	char	**new;

	i = 0;
	tmp = NULL;
	new = NULL;
	while (content[i])
	{
		tmp = ft_split(content[i], ' ');
		new = join_array(new, tmp);
		i++;
	}
	return (new);
}

char	**echeck_for_spliting(char **content)
{
	int		i;
	char	**tmp;
	char	**new;

	i = 0;
	tmp = NULL;
	new = NULL;
	while (content[i])
	{
		tmp = ft_export_split(content[i], ' ');
		new = join_array(new, tmp);
		i++;
	}
	return (new);
}
