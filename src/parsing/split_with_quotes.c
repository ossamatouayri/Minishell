/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aabouriz <aabouriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/15 14:42:56 by ostouayr          #+#    #+#             */
/*   Updated: 2025/05/09 19:58:35 by aabouriz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	count_words_with_quotes(char *s, char c)
{
	int	count;
	char quote;

	count = 0;
	while (*s)
	{
		while (*s && *s == c)
			s++;
		if (*s)
			count++;
		while (*s && *s != c)
		{
			if (*s && (*s == '"' || *s == '\''))
			{
				quote = *s;
				s++;
				while (*s && *s != quote)
					s++;
			}
			s++;
		}
	}
	return (count);
}
int len_to_separator(char *s, char c)
{
	int i;
	char quote;

	i = 0;
	while (s[i] && ((s[i] == '"' || s[i] == '\'') || (s[i] != c)))
	{
		if (s[i] && (s[i]  == '"' || s[i] == '\''))
		{
			quote = s[i];
			i++;
			while(s[i] && s[i] != quote)
				i++;
		}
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

void	free_strings(char **strings, size_t i)
{
	while (i > 0)
		free(strings[--i]);
	free(strings);
}

char	**filler(char const *s, char c, size_t word_len)
{
	char	**strings;
	size_t	i;
	char quote;

	strings = (char **) ft_malloc((word_len + 1) * sizeof(char *));
	if (!strings)
		return (NULL);
	i = 0;
	while (i < word_len)
	{
		while (*s && *s == c)
			s++;
		if (*s)
		{
			strings[i] = copy_words((char *)s, c);
			if (!strings[i])
			{
				//return (free_strings(strings, i), NULL);
				return (NULL);
			}
			i++;
		}
		while (*s && *s != c)
		{
			if (*s && (*s == '"' || *s == '\''))
			{
				quote = *s;
				s++;
				while (*s && *s != quote)
					s++;
			}
			s++;
		}
	}
	return (strings[i] = NULL, strings);
}

char	**ft_split_with_quotes(char const *s, char c)
{
	char	**strings;
	int	word_len;

	if (!s)
		return (NULL);
	word_len = count_words_with_quotes((char *)s, c);
	strings = filler (s, c, word_len);
	return (strings);
}
