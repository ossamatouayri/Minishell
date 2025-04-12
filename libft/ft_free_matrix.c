/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_free_matrix.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ostouayr <ostouayr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/12 18:25:47 by aabouriz          #+#    #+#             */
/*   Updated: 2025/04/11 19:31:32 by ostouayr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_free_matrix(char **matrix)
{
	char	**saver;

	if(!matrix || !*matrix)
		return;
	saver = matrix;
	while (*matrix)
	{
		free (*matrix);
		matrix++;
	}
	free (saver);
}
/*
	This function is used to free a 2d array
*/
