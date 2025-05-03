/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstnew_newlst.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ostouayr <ostouayr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/02 14:19:36 by ostouayr          #+#    #+#             */
/*   Updated: 2025/05/03 21:52:22 by ostouayr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void complet_lstnew_lst(t_cmdl **new, char **content)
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
	else if (!ft_strncmp(content[0], "exit", 5))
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
t_cmdl	*ft_lstnew_newlst(char **content)
{
	t_cmdl	*new;

	if (!*content || !content)
		return (NULL);
	new = (t_cmdl *) malloc(sizeof(t_cmdl));
	if (!new)
		return (NULL);
	new->content = content;
	new->next = NULL;
	complet_lstnew_lst(&new, content);
	return (new);
}
