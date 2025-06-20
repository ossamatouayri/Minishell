/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_export_split.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ostouayr <ostouayr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/31 09:36:20 by aabouriz          #+#    #+#             */
/*   Updated: 2025/06/19 18:01:19 by ostouayr         ###   ########.fr       */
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

// static void	free_split(char **splt, size_t words_index)
// {
// 	while (words_index > 0)
// 	{
// 		words_index--;
// 		free(splt[words_index]);
// 	}
// 	free(splt);
// }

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
	{
		word[counter] = s[counter];
		counter++;
	}
	if (s[counter] == '=')
	{
		while (s[counter])
		{
			word[counter] = s[counter];
			counter++;
		}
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
/*
int	main(void)
{
	char	**splt;

	splt = ft_split (";;iiernr;drgre;ererg,;ergerge;erwrf;wefwf;;;;", ';');
	printf ("\n%s\n\n", splt[0]);
	printf ("\n%s\n\n", splt[1]);
	printf ("\n%s\n\n", splt[2]);
	printf ("\n%s\n\n", splt[3]);
	printf ("\n%s\n\n", splt[4]);
	printf ("\n%s\n\n", splt[5]);
	printf ("\n%s\n\n", splt[6]);
	return (0);
}
*/
