/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wildcard_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ostouayr <ostouayr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/24 17:42:09 by ostouayr          #+#    #+#             */
/*   Updated: 2025/05/24 17:42:24 by ostouayr         ###   ########.fr       */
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

int	count_new_len(char **arr, DIR *dir, int *status)
{
	int				i;
	int				count;
	struct dirent	*entry;

	i = -1;
	count = 0;
	while (arr[++i])
	{
		*status = 1;
		if (find_astrict(arr[i], '*'))
		{
			while ((entry = readdir(dir)))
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
