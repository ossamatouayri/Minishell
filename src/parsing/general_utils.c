/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   general_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aabouriz <aabouriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/24 17:53:00 by ostouayr          #+#    #+#             */
/*   Updated: 2025/06/05 10:43:13 by aabouriz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	len_to_separator(char *s, char c)
{
	int		i;
	char	quote;

	i = 0;
	while (s[i] && ((s[i] == '"' || s[i] == '\'')
			|| (s[i] != c && s[i] != '\t')))
	{
		if (s[i] && (s[i] == '"' || s[i] == '\''))
		{
			quote = s[i];
			i++;
			while (s[i] && s[i] != quote)
				i++;
		}
		if (s[i])
			i++;
	}
	return (i);
}

int	count_new_size(char *str)
{
	int		i;
	char	quote;

	i = 0;
	while (*str)
	{
		quote = '\0';
		if (*str == '\'' || *str == '\"')
		{
			quote = *str;
			str++;
		}
		while (*str && *str != quote)
		{
			if ((*str == '\'' || *str == '\"')
				&& (quote == '\0'))
				break ;
			str++;
			i++;
		}
		if (*str && quote != '\0')
			str++;
	}
	return (i);
}

int	check_is_operator(char *operator)
{
	if (ft_strncmp(operator, "&&", 2) && ft_strncmp(operator, "||", 2) \
	&& ft_strncmp(operator, "|", 1) && ft_strncmp(operator, "&", 1))
		return (1);
	return (0);
}

int	is_operator(char op)
{
	if (op == '&' || op == '|' || op == '>' || op == '<')
		return (1);
	return (0);
}

int	inside_single_quote(char *str, int i)
{
	int		j;
	char	quote;

	j = 0;
	while (str[j] != '\0')
	{
		quote = '\0';
		if (str[j] == '\'' || str[j] == '\"')
			quote = str[j++];
		while (str[j] && str[j] != quote)
		{
			if (quote != '\'' && quote != '\"'
				&& (str[j] == '\'' || str[j] == '\"'))
				break ;
			if (str[j] == '$' && j == i && quote == '\'')
				return (1);
			j++;
		}
		if (str[j] && str[j] == quote)
		{
			quote = '\0';
			j++;
		}
	}
	return (0);
}
