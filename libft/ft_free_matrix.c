/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_free_matrix.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blessed <blessed@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/19 18:47:56 by blessed           #+#    #+#             */
/*   Updated: 2025/05/19 18:50:02 by blessed          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_free_matrix(char **matrix)
{
	char	**saver;

	if (!matrix || !*matrix)
		return ;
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
