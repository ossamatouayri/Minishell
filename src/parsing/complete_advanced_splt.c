/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complete_advanced_splt.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aabouriz <aabouriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/23 15:17:19 by ostouayr          #+#    #+#             */
/*   Updated: 2025/06/05 17:52:19 by aabouriz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	checksep(char c, char *charset)
{
	int	i;

	i = 0;
	if (!c)
		return (0);
	while (charset[i])
	{
		if (c == charset[i])
		{
			return (1);
		}
		i++;
	}
	return (0);
}

int	complet_count_words(char *str, int *i, int *len, int *op)
{
	char	*charset;

	charset = "&|<>()";
	while ((str[*i] != '\0' && checksep(str[*i], charset)))
	{
		if (str[*i] == '&' && str[*i + 1] != '&')
			return (-1);
		else if (str[*i] == '&' && str[*i + 1] == '&')
			*i = *i + 1;
		else if (str[*i] == '|' && str[*i + 1] == '|')
			*i = *i + 1;
		if (*i && (checksep(str[*i], "()&") || (str[*i] != str[*i - 1])))
			*op = 0;
		if (*op == 0)
			*len = *len + 1;
		*op = *op + 1;
		if (*op > 2)
			return (-1);
		*i = *i + 1;
	}
	return (0);
}

void	complet_count_words2(char *str, int *i)
{
	char	quote;
	char	*charset;

	charset = "&|<>()";
	while ((str[*i] != '\0' && !checksep(str[*i], charset)))
	{
		if (str[*i] != '\0' && (str[*i] == '"' || str[*i] == '\''))
		{
			quote = str[*i];
			*i = *i + 1;
			while (str[*i] != '\0' && str[*i] != quote)
			{
				*i = *i + 1;
			}
		}
		if (str[*i])
			*i = *i + 1;
	}
}

int	count_words(char *str)
{
	int	i;
	int	len;
	int	op;

	op = 0;
	i = 0;
	len = 0;
	while (str[i] != '\0')
	{
		if (complet_count_words(str, &i, &len, &op) == -1)
			return (-1);
		if (str[i] != '\0')
			len++;
		complet_count_words2(str, &i);
		op = 0;
	}
	return (len);
}

char	*copy_word(char *str, char *charset, int status)
{
	int		i;
	int		len;
	char	*word;

	i = 0;
	len = 0;
	if (status == 1)
		len = lentosep(str, charset);
	else if (checksep(str[i + 1], "<>&|") && str[i] == str[i + 1])
		len = 2;
	else if (checksep(str[i + 1], "<>&|") && str[i] != str[i + 1])
		len = 1;
	else if (!checksep(str[i + 1], "<>&|"))
		len = 1;
	word = (char *)ft_malloc(sizeof(char) * (len + 1));
	if (!word)
		return (NULL);
	while (i < len)
	{
		word[i] = str[i];
		i++;
	}
	word[i] = '\0';
	return (word);
}
