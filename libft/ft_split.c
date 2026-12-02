/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sabrinalima <sabrinalima@student.42.fr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/13 12:27:25 by sabrinalima       #+#    #+#             */
/*   Updated: 2026/11/13 14:18:57 by sabrinalima      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <stdio.h>

static	size_t	count_words(char const *s, char c)
{
	size_t	i;
	size_t	in_word;
	size_t	count;

	i = 0;
	in_word = 0;
	count = 0;
	while (s[i] != '\0')
	{
		if (s[i] == c)
			in_word = 0;
		if (s[i] != c && in_word == 0)
		{
			in_word = 1;
			count++;
		}
		i++;
	}
	return (count);
}

static	char	*get_word(char const *s, size_t start, size_t end)
{
	char	*word;

	word = malloc((end - start) + 1);
	if (word == NULL)
		return (NULL);
	ft_memcpy(word, s + start, end - start);
	word[end - start] = '\0';
	return (word);
}

static	int	fill_words(char **result, char const *s, char c)
{
	size_t	i;
	size_t	start;
	size_t	j;

	i = 0;
	j = 0;
	while (s[i])
	{
		while (s[i] == c)
			i++;
		if (s[i])
		{
			start = i;
			while (s[i] && s[i] != c)
				i++;
			result[j] = get_word(s, start, i);
			if (!result[j])
				return (0);
			j++;
		}
	}
	return (1);
}

char	**ft_split(char const *s, char c)
{
	char	**result;
	size_t	count;

	count = count_words(s, c);
	result = malloc((count + 1) * sizeof(char *));
	if (!result)
		return (NULL);
	if (!fill_words(result, s, c))
		return (NULL);
	result[count] = NULL;
	return (result);
}

#ifdef TEST_FT_SPLIT

int	main(void)
{
	char	**words;
	size_t	i;

	words = ft_split("  libft   split   42  ", ' ');
	if (words == NULL)
		return (1);
	i = 0;
	while (words[i] != NULL)
	{
		printf("[%zu] %s\n", i, words[i]);
		free(words[i]);
		i++;
	}
	free(words);
	return (0);
}
#endif
