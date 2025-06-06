/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   advanced_split.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blessed <blessed@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 15:31:33 by blessed           #+#    #+#             */
/*   Updated: 2025/06/06 12:29:27 by blessed          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	lentosep(char *str, char *charset)
{
	int		i;
	char	quote;

	i = 0;
	while ((str[i] == '"' || str[i] == '\'')
		|| (str[i] != '\0' && !checksep(str[i], charset)))
	{
		if (str[i] != '\0' && (str[i] == '"' || str[i] == '\''))
		{
			quote = str[i];
			i++;
			while (str[i] != '\0' && str[i] != quote)
				i++;
		}
		if (str[i])
			i++;
	}
	return (i);
}

void	complet_fill_split1(char **str, int *j, int *i, char **result)
{
	char	*charset;

	charset = "&|<>()";
	while (**str != '\0' && checksep(**str, charset))
	{
		if (*i == 0 || checksep(**str, charset))
		{
			result[*j] = copy_word(*str, charset, 0);
			*j = *j + 1;
		}
		if (checksep(*(*str + 1), "<>&|") && **str == *(*str + 1))
			*str = *str + 2;
		else
			*str = *str + 1;
		*i = *i + 1;
	}
}

void	complet_fill_split2(char **str, char quote)
{
	char	*charset;

	charset = "&|<>()";
	while (**str != '\0' && !checksep(**str, charset))
	{
		if (**str != '\0' && (**str == '"' || **str == '\''))
		{
			quote = **str;
			*str = *str + 1;
			while (**str != '\0' && **str != quote)
				*str = *str + 1;
		}
		if (**str)
			*str = *str + 1;
	}
}

void	complete_split(char **result, char *str, char *charset)
{
	int		i;
	int		j;
	char	quote;

	i = 0;
	j = 0;
	quote = '\0';
	while (*str != '\0')
	{
		complet_fill_split1(&str, &j, &i, result);
		if (*str != '\0')
			result[j++] = copy_word(str, charset, 1);
		complet_fill_split2(&str, quote);
		i = 0;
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
	if (len == -1)
		return (ft_put_message(SYN_ERR, NULL), NULL);
	result = (char **)ft_malloc(sizeof(char *) * (len + 1), 0);
	if (!result)
		return (0);
	complete_split(result, str, charset);
	return (result);
}
