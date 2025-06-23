/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_export_split.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aabouriz <aabouriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/31 09:36:20 by aabouriz          #+#    #+#             */
/*   Updated: 2025/06/23 12:58:25 by aabouriz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static size_t	ft_count_words(char const *s, char c)
{
	size_t	counter;
	size_t	index;

	counter = 0;
	index = 0;
	while (s[index] && s[index] != '=')
	{
		while (s[index] && s[index] == c)
			index++;
		if (s[index] && s[index] != c)
			counter++;
		while (s[index] && s[index] != c && s[index] != '=')
			index++;
	}
	return (counter);
}

static char	*dup_word(char const *s, char c)
{
	char	*word;
	size_t	counter;

	counter = 0;
	while (s[counter] && s[counter] != c && s[counter] != '=')
		counter++;
	if (s[counter] == '=')
	{
		while (s[counter])
			counter++;
	}
	word = (char *)ft_malloc(counter + 1, 0);
	if (!word)
		return (NULL);
	counter = 0;
	while (s[counter] && s[counter] != c && s[counter] != '=')
		word[counter] = s[counter++];
	if (s[counter] == '=')
	{
		while (s[counter])
			word[counter] = s[counter++];
	}
	word[counter] = '\0';
	return (word);
}

static char	**filler(char **splt, char const *s, char c, size_t words)
{
	size_t	words_index;

	words_index = 0;
	while (words_index < words)
	{
		while (*s && *s == c)
			s++;
		if (*s && *s != c && *s != '=')
		{
			splt[words_index] = dup_word(s, c);
			if (!splt[words_index])
				return (NULL);
			words_index++;
		}
		while (*s && *s != c)
			s++;
	}
	splt[words_index] = NULL;
	return (splt);
}

char	**ft_export_split(char *s, char c)
{
	char	**splt;
	size_t	words;

	if (!s)
		return (NULL);
	words = ft_count_words(s, c);
	splt = (char **)ft_malloc(sizeof(char *) * (words + 1), 0);
	if (!splt)
		return (NULL);
	splt = filler(splt, s, c, words);
	return (splt);
}
