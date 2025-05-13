/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validat_syntax_err.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ostouayr <ostouayr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/07 14:22:15 by ostouayr          #+#    #+#             */
/*   Updated: 2025/05/10 18:57:00 by ostouayr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int is_valid_place_last(char *operator)
{
	if (ft_strncmp(operator, "&&", 2) && ft_strncmp(operator, "||", 2) \
	&& ft_strncmp(operator, "|", 1) && ft_strncmp(operator, "&", 1)
	&& ft_strncmp(operator, ">", 1) && ft_strncmp(operator, ">>", 1)
	&& ft_strncmp(operator, "<", 1) && ft_strncmp(operator, "<<", 1))
		return (1);
	return (0);
}

int	is_valid_place_first(char *operator)
{
	if (ft_strncmp(operator, "&&", 2) && ft_strncmp(operator, "||", 2) \
	&& ft_strncmp(operator, "|", 1) && ft_strncmp(operator, "&", 1))
		return (1);
	return (0);
}
int	is_place(t_cmdl **cmds)
{
	t_cmdl *node;

	node = *cmds;
	if (!is_valid_place_first(node->content[0]))
		return (printf("syntax error near unexpected token `%s'\n", node->content[0]), 0);
	while (node)
	{
		if (node->next != NULL)
		{
			if (!is_valid_place_last(node->content[0]) && !is_valid_place_first(node->next->content[0]))
				return (printf("syntax error near unexpected token `%s'\n", node->content[0]), 0);
			else if (!is_valid_place_first(node->content[0]) && !is_valid_place_first(node->next->content[0]))
				return (printf("syntax error near unexpected token `%s'\n", node->content[0]), 0);
			else if (check_redirections(node->content[0]) && check_redirections(node->next->content[0]))
				return (printf("syntax error near unexpected token `%s'\n", node->content[0]), 0);
		}
		else if (node->next == NULL)
		{
			if (!is_valid_place_last(node->content[0]))
				return (printf("syntax error near unexpected token `%s'\n", node->content[0]), 0);
		}
		node = node->next;
	}
	return (1);
}
int check_closed_parentheses(t_cmdl **cmds)
{
	int check;
	t_cmdl *node;

	node = *cmds;
	check  = 0;
	while (node)
	{
		if (!ft_strncmp(node->content[0], "(", 2))
			check++;
		else if (!ft_strncmp(node->content[0], ")", 2) && check)
			check--;
		else if (!ft_strncmp(node->content[0], ")", 2) && !check)
			return (ft_putstr_fd("syntax error near unexpected token `)'\n", 2), 0);
		node = node->next;
	}
	if (check)
		return (ft_putstr_fd("syntax error near unexpected token `('\n", 2), 0);
	return (1);
}
int check_is_operator(char *operator)
{
	if (ft_strncmp(operator, "&&", 2) && ft_strncmp(operator, "||", 2) \
	&& ft_strncmp(operator, "|", 1) && ft_strncmp(operator, "&", 1)
	&& ft_strncmp(operator, ">", 1) && ft_strncmp(operator, ">>", 1)
	&& ft_strncmp(operator, "<", 1) && ft_strncmp(operator, "<<", 1))
		return (1);
	return (0);
}
