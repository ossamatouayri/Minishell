/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstnew_newlst.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blessed <blessed@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/02 14:19:36 by ostouayr          #+#    #+#             */
/*   Updated: 2025/05/19 18:46:10 by blessed          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	complet_lstnew_lst(t_cmdl **new, char **content, char *type)
{
	if (!ft_strncmp(type, "<", 2))
	{
		(*new)->type = e_file;
		(*new)->token_type = e_filein;
	}
	else if(!ft_strncmp(type, ">", 2))
	{
		(*new)->type = e_file;
		(*new)->token_type = e_fileout;
	}
	else if (!ft_strncmp(type, ">>", 3))
	{
		(*new)->type = e_file;
		(*new)->token_type = e_appand;
	}
	else if (!ft_strncmp(type, "<<", 3))
		(*new)->type = e_delemeter;
	else if (!ft_strncmp(content[0], "&&", 3))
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
	else if (!ft_strncmp(content[0], "<", 2))
	{
		(*new)->type = e_redirect;
		(*new)->token_type = e_in;
	}
	else if (!ft_strncmp(content[0], ">", 2))
	{
		(*new)->type = e_redirect;
		(*new)->token_type = e_out;
	}
	else if (!ft_strncmp(content[0], "<<", 3))
	{
		(*new)->type = e_redirect;
		(*new)->token_type = e_heredoc;
	}
	else if (!ft_strncmp(content[0], ">>", 3))
	{
		(*new)->type = e_redirect;
		(*new)->token_type = e_appand;
	}
	else
		(*new)->type = e_cmd;
}

t_cmdl	*ft_lstnew_newlst(char **content, char *type)
{
	t_cmdl	*new;

	if (!*content || !content)
		return (NULL);
	new = (t_cmdl *) ft_malloc(sizeof(t_cmdl));
	if (!new)
		return (NULL);
	new->content = content;
	new->pipe.fd_read = -1;
	new->pipe.fd_write = -1;
	new->pipe.option = -1;
	new->fd = -1;
	new->next = NULL;
	complet_lstnew_lst(&new, content, type);
	return (new);
}
