/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils1.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ostouayr <ostouayr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/14 18:05:46 by ostouayr          #+#    #+#             */
/*   Updated: 2025/05/20 14:15:46 by ostouayr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int is_operator_for_options(char *cmd)
{
	if (!cmd)
		return (0);
	if (!ft_strncmp(cmd, "&&", 3) || !ft_strncmp(cmd, "||", 3))
		return (1);
	return (0);
}

int check_redirections(char *content)
{
	if (!content)
		return (0);
	if (!ft_strncmp(content, ">", 2) || !ft_strncmp(content, ">>", 3) ||
		!ft_strncmp(content, "<", 2) || !ft_strncmp(content, "<<", 3))
		return (1);
	return (0);
}

int count_len_after_remove_quotes(char *delimiter)
{
	int i;
	char quote;
	int len;

	i = 0;
	len = 0;
	while (delimiter[i])
	{
		if (delimiter[i] == '\'' || delimiter[i] == '\"')
		{
			quote = delimiter[i];
			i++;
		}
		while (delimiter[i] && delimiter[i] != quote)
		{
			len++;
			i++;
		}
		if (delimiter[i])
			i++;
	}
	return (len);
}

void ft_put_message(int status, char *str)
{
	if (status == 2)
	{
		if (!str)
			ft_putstr_fd("syntax error near unexpected token \n", 1);
		else
			printf("syntax error near unexpected token `%s'\n", str);
		g_ob.exit_statu = 2;
	}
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
	len = count_words(str);
	if (len ==  -1)
		return (ft_putstr_fd("syntax error near unexpected token \n", 1), NULL);
	result = (char **)ft_malloc(sizeof(char *) * (len + 1));
	if (!result)
		return (0);
	complete_split(result, str, charset);
	return (result);
}
