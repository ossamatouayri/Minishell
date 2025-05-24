/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   split_with_quotes.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ostouayr <ostouayr@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/15 14:42:56 by ostouayr          #+#    #+#             */
/*   Updated: 2025/05/24 15:38:18 by ostouayr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	count_words_with_quotes(char *s, char c)
{
	int		count;
	char	quote;

	count = 0;
	while (*s)
	{
		while (*s && (*s == c || *s == '\t'))
			s++;
		if (*s)
			count++;
		while (*s && (*s != c && *s != '\t'))
		{
			if (*s && (*s == '"' || *s == '\''))
			{
				quote = *s;
				s++;
				while (*s && *s != quote)
					s++;
			}
		if (*s)
			s++;
		}
	}
	return (count);
}
int	len_to_separator(char *s, char c)
{
	int		i;
	char	quote;

	i = 0;
	while (s[i] && ((s[i] == '"' || s[i] == '\'')
		|| (s[i] != c && s[i] != '\t')))
	{
		if (s[i] && (s[i]  == '"' || s[i] == '\''))
		{
			quote = s[i];
			i++;
			while(s[i] && s[i] != quote)
				i++;
		}
		if (s[i])
			i++;
	}
	return (i);
}

char	*copy_words(char *s, char c)
{
	size_t	i;
	size_t	count_len;
	char	*copy;

	i = 0;
	count_len = len_to_separator(s, c);
	copy = (char *) ft_malloc((count_len + 1) * sizeof(char));
	if (!copy)
		return (NULL);
	while (i < count_len)
	{
		copy[i] = s[i];
		i++;
	}
	copy[i] = '\0';
	return (copy);
}

char	**filler(char *s, char c, size_t word_len)
{
	char	**strings;
	size_t	i;
	char quote;

	quote = '\0';
	strings = (char **) ft_malloc((word_len + 1) * sizeof(char *));
	if (!strings)
		return (NULL);
	i = 0;
	while (i < word_len)
	{
		while (*s && (*s == c || *s == '\t'))
			s++;
		if (*s)
		{
			strings[i] = copy_words((char *)s, c);
			if (!strings[i])
			{
				return (NULL);
			}
			i++;
		}
		complet_fill_split(&s, quote, c);
	}
	return (strings[i] = NULL, strings);
}

void complet_fill_split(char **s, char quote, char c)
{
	while (**s && (**s != c && **s != '\t'))
	{
		if (**s && (**s == '"' || **s == '\''))
		{
			quote = **s;
			*s = *s + 1;
			while (**s && **s != quote)
				*s = *s + 1;
		}
	if (**s)
		*s = *s + 1;
	}
}

char	**ft_split_with_quotes(char *s, char c)
{
	char	**strings;
	int	word_len;

	if (!s)
		return (NULL);
	word_len = count_words_with_quotes((char *)s, c);
	strings = filler (s, c, word_len);
	return (strings);
}
