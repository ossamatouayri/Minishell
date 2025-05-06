/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   b_export_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aabouriz <aabouriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 15:41:23 by blessed           #+#    #+#             */
/*   Updated: 2025/05/06 18:50:16 by aabouriz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void	update_env(char *arg)
{
	size_t	len_to_plus;
	size_t	len_to_equal;

	len_to_plus = ft_strlento(arg, '+');
	len_to_equal = ft_strlento(arg, '=');
	if (len_to_plus != -1)
	{
		if (!ft_str_isalnum(arg, len_to_plus) || arg[len_to_plus + 1] != '=')
		{
			ft_putendl_fd("Error: export: non valid identifier", 2);
			global_ob.exit_statu = 1;
			return ;
		}
	}
}
