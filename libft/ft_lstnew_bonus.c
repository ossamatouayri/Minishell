/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstnew_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blessed <blessed@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/28 13:51:04 by blessed           #+#    #+#             */
/*   Updated: 2025/06/06 12:25:23 by blessed          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static void	init_type(t_cmdl **new, char **content)
{
	if (!ft_strncmp(content[0], "&&", 3))
		(*new)->type = e_and;
	else if (!ft_strncmp(content[0], "||", 3))
		(*new)->type = e_or;
	else if (!ft_strncmp(content[0], "|", 2))
		(*new)->type = e_pipe;
	else if (!ft_strncmp(content[0], "(", 2))
		(*new)->type = e_open;
	else if (!ft_strncmp(content[0], ")", 2))
		(*new)->type = e_close;
	else if (!ft_strncmp(content[0], "echo", 5))
	{
		(*new)->type = e_builtin;
		(*new)->builtin_type = e_echo;
	}
	else if (!ft_strncmp(content[0], "env", 4))
	{
		(*new)->type = e_builtin;
		(*new)->builtin_type = e_env;
	}
	else if (!ft_strncmp(content[0], "pwd", 4))
	{
		(*new)->type = e_builtin;
		(*new)->builtin_type = e_pwd;
	}
}

void	complet_lstnew(t_cmdl **new, char **content)
{
	init_type(new, content);
	if (!ft_strncmp(content[0], "exit", 5))
	{
		(*new)->type = e_builtin;
		(*new)->builtin_type = e_exit;
	}
	else if (!ft_strncmp(content[0], "export", 7))
	{
		(*new)->type = e_builtin;
		(*new)->builtin_type = e_export;
	}
	else if (!ft_strncmp(content[0], "cd", 3))
	{
		(*new)->type = e_builtin;
		(*new)->builtin_type = e_cd;
	}
	else if (!ft_strncmp(content[0], "unset", 6))
	{
		(*new)->type = e_builtin;
		(*new)->builtin_type = e_unset;
	}
	else
		(*new)->type = e_cmd;
}

t_cmdl	*ft_lstnew(char **content)
{
	t_cmdl	*new;

	new = (t_cmdl *) ft_malloc(sizeof(t_cmdl), 0);
	if (!new)
		return (NULL);
	new->content = content;
	new->next = NULL;
	return (new);
}
/*
int	main(void)
{
	t_list	*head;
	t_list	*current;
	int		arr[4] = {42, 1337, 21, 1336};

	head = (t_list *)ft_malloc (sizeof (t_list));
	head->next = (t_list *)ft_malloc (sizeof (t_list));
	head->next->next = (t_list *)ft_malloc (sizeof (t_list));
	head->next->next->next = ft_lstnew(&arr[3]);
	head->content = &arr[0];
	head->next->content = &arr[1];
	head->next->next->content = &arr[2];
	current = head;
	while (current && current->content)
	{
		printf ("%d\n", *((int *)(current->content)));
		current = current->next;
	}
	return (0);
}
*/
