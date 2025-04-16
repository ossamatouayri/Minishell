/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstnew_v2.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ostouayr <ostouayr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/16 18:05:11 by ostouayr          #+#    #+#             */
/*   Updated: 2025/04/16 18:18:40 by ostouayr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

t_envp	*ft_lstnew_v2(char *key)
{
	t_envp	*new;

	new = (t_envp *) malloc(sizeof(t_envp));
	if (!new)
		return (NULL);
	new->key = key;
	new->next = NULL;
	return (new);
}
