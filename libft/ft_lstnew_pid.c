/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstnew_pid.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aabouriz <aabouriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/08 15:06:37 by aabouriz          #+#    #+#             */
/*   Updated: 2025/05/09 19:35:42 by aabouriz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

t_pid	*ft_lstnew_pid(int pid)
{
	t_pid	*new;

	new = (t_pid *) ft_malloc(sizeof(t_pid));
	if (!new)
		return (NULL);
	new->pid = pid;
	new->next = NULL;
	return (new);
}
