/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils3.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ostouayr <ostouayr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/07 14:20:35 by ostouayr          #+#    #+#             */
/*   Updated: 2025/05/07 14:21:23 by ostouayr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int is_operator(char op)
{
	if (op  == '&' || op == '|' || op == '>' || op == '<')
		return (1);
	return (0);
}
int check_many_operators(char *str)
{
	int i;
	int len;

	i = 0;
	while (str[i])
	{
		len = 0;
		while (str[i] && is_operator(str[i]))
		{
			len++;
			i++;
		}
		if (len > 2)
			return (0);
		i++;
	}
	return (1);
}
char	**advanced_split(char *str, char *charset)
{
	int		i;
	char	**result;
	int		len;
	int		j;

	i = 0;
	j = 0;
	(void)i;
	(void)j;
	len = count_words(str, charset);
	if (len ==  -1 || !check_many_operators(str))
		return (ft_putstr_fd("syntax error\n", 1), NULL);
	result = (char **)malloc(sizeof(char *) * (len + 1));
	if (!result)
		return (0);
	complete_split(result, str, charset);
	return (result);
}
