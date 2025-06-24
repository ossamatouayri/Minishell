/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils1.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aabouriz <aabouriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/14 18:05:46 by ostouayr          #+#    #+#             */
/*   Updated: 2025/06/24 15:20:26 by aabouriz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	is_operator_for_options(char *cmd)
{
	if (!cmd)
		return (0);
	if (!ft_strncmp(cmd, "&&", 3) || !ft_strncmp(cmd, "||", 3))
		return (1);
	return (0);
}

int	check_redirections(char *content)
{
	if (!content)
		return (0);
	if (!ft_strncmp(content, ">", 2) || !ft_strncmp(content, ">>", 3)
		|| !ft_strncmp(content, "<", 2) || !ft_strncmp(content, "<<", 3))
		return (1);
	return (0);
}

int	count_len_after_remove_quotes(char *delimiter)
{
	int		i;
	char	quote;
	int		len;

	i = 0;
	len = 0;
	quote = '\0';
	while (delimiter[i])
	{
		if (delimiter[i] == '\'' || delimiter[i] == '\"')
		{
			quote = delimiter[i];
			i++;
		}
		while (delimiter[i] && delimiter[i] != quote && \
		!(quote == '\0' && (delimiter[i] == '\'' || delimiter[i] == '\"')))
		{
			len++;
			i++;
		}
		if (delimiter[i] && \
		!(quote == '\0' && (delimiter[i] == '\'' || delimiter[i] == '\"')))
			i++;
	}
	return (len);
}

void	ft_put_message(int status, char *str)
{
	if (status == 2)
	{
		if (!str)
			ft_putstr_fd ("syntax error near unexpected token \n", 2);
		else
			ft_cerror ("syntax error near unexpected token: ", str, 2, 0);
		g_exit_statu = 2;
	}
}

char	*ft_strncpy(char *dest, char *src, int n)
{
	int	i;

	i = 0;
	while (i < n && src[i] != '\0')
	{
		dest[i] = src[i];
		i++;
	}
	while (i < n)
	{
		dest[i] = '\0';
		i++;
	}
	return (dest);
}
