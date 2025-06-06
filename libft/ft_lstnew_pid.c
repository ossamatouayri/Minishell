/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstnew_pid.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blessed <blessed@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/08 15:06:37 by aabouriz          #+#    #+#             */
/*   Updated: 2025/06/06 12:27:12 by blessed          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

t_pid	*ft_lstnew_pid(int pid)
{
	t_pid	*new;

	new = (t_pid *) ft_malloc(sizeof(t_pid), 0);
	if (!new)
		return (NULL);
	new->pid = pid;
	new->next = NULL;
	return (new);
}
