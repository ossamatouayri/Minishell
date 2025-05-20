/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validat_syntax_err2.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ostouayr <ostouayr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/07 14:23:04 by ostouayr          #+#    #+#             */
/*   Updated: 2025/05/16 21:05:46 by ostouayr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int check_syntax_inside_parentheses(t_cmdl **cmds)
{
	t_cmdl *node;

	node = *cmds;
	while (node)
	{
		if (node->next)
		{
			if (!ft_strncmp(node->content[0], "(", 1) && !check_is_operator(node->next->content[0]) && \
				ft_strncmp(node->next->content[0], "(", 1))
				return (printf("syntax error near unexpected token `%s'\n", node->next->content[0]), 0);
			else if ((check_redirections(node->content[0]) || !check_is_operator(node->content[0]))
				&& !ft_strncmp(node->next->content[0], ")", 1))
				return (printf("syntax error near unexpected token `%s'\n", node->next->content[0]), 0);
			else if (!ft_strncmp(node->content[0], "(", 1) && !ft_strncmp(node->next->content[0], ")", 1))
				return (printf("syntax error near unexpected token `%s'\n", node->next->content[0]), 0);
			else if (!ft_strncmp(node->content[0], ")", 1) && check_is_operator(node->next->content[0]) &&\
				 ft_strncmp(node->next->content[0], ")", 1))
				return (printf("syntax error near unexpected token `%s'\n", node->next->content[0]), 0);
			else if (check_is_operator(node->content[0]) && !ft_strncmp(node->next->content[0], "(", 1) && \
				ft_strncmp(node->content[0], "(", 1))
				return (printf("syntax error near unexpected token `%s'\n", node->content[0]), 0);
		}
		node = node->next;
	}
	return (1);
}

int check_syntax_error(t_cmdl **cmds, char *line)
{
	if(!check_for_unclosed_quote(line))
		return (0);
	else if (!is_place(cmds))
		return (0);
	else if (!check_syntax_inside_parentheses(cmds))
		return (0);
	else if (!check_closed_parentheses(cmds))
		return (0);
	return (1);
}
int check_for_unclosed_quote(char *str)
{
	int i;
	char quote;

	i = 0;
	while (str[i] != '\0')
	{
		if (str[i] == '"' || str[i] == '\'')
		{
			quote = str[i];
			i++;
			while (str[i] && str[i] != quote)
				i++;
			if(str[i] != quote)
				return (printf("syntax error near unexpected token `%c'\n", quote), 0);
		}
		i++;
	}
	return (1);
}

int is_operator(char op)
{
	if (op  == '&' || op == '|' || op == '>' || op == '<')
		return (1);
	return (0);
}
int check_many_operators(char *str)
{
	int i;
	char quote;

	i = 0;
	while (str[i])
	{
		if (str[i] == '"' || str[i] == '\'')
		{
			quote = str[i];
			i++;
		}
		while (str[i] && str[i] != quote)
			i++;
		i++;
	}
	return (1);
}
