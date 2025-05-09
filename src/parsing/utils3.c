/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils3.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aabouriz <aabouriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/07 14:20:35 by ostouayr          #+#    #+#             */
/*   Updated: 2025/05/09 19:35:42 by aabouriz         ###   ########.fr       */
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
	if (len ==  -1)
		return (ft_putstr_fd("syntax error\n", 1), NULL);
	result = (char **)ft_malloc(sizeof(char *) * (len + 1));
	if (!result)
		return (0);
	complete_split(result, str, charset);
	return (result);
}
