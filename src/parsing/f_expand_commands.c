/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   f_expand_commands.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ostouayr <ostouayr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/19 16:10:17 by ostouayr          #+#    #+#             */
/*   Updated: 2025/06/19 17:42:56 by ostouayr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

// int	is_inside_quotes(char *str)
// {
// 	int		i;
// 	char	quote;

// 	i = 0;
// 	while (str[i])
// 	{
// 		quote = '\0';
// 		if (str[i] == '\'' || str[i] == '\"')
// 		{
// 			quote = str[i];
// 			i++;
// 		}
// 		if (i > 0 && quote == '\0')
// 			return (0);
// 		if (str[i] && str[i] != quote && (quote == '\'' || quote == '\"'))
// 			return (1);
// 		if (str[i])
// 			i++;
// 	}
// 	return (0);
// }

// int	split_or_not(char **content)
// {
// 	int	i;
// 	int	j;

// 	i = 0;
// 	if (!content)
// 		return (0);
// 	while (content[i])
// 	{
// 		is_inside_quotes(content[i]);
// 		i++;
// 	}
// 	return (0);
// }

char	**echeck_for_spliting(char **content)
{
	int		i;
	char	**tmp;
	char	**new;

	i = 0;
	tmp = NULL;
	new = NULL;
	while (content[i])
	{
		tmp = ft_export_split(content[i], ' ');
		new = join_array(new, tmp);
		i++;
	}
	return (new);
}

void	f_expand_commands(t_cmdl **cmds, t_envp *envlst)
{
	t_cmdl	*node;

	node = *cmds;
	while (node)
	{
		if (!ft_strcmp(node->content[0], "<<"))
			node = node->next;
		else if (search_for_dollar(node->content))
		{
			node->content = expand_values(node->content, envlst);
			if (node->type == e_builtin || node->builtin_type == e_export)
				node->content = echeck_for_spliting(node->content);
			else
				node->content = check_for_spliting(node->content);
		}
		node = node->next;
	}
}
