/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_args.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: angmarqu <angmarqu@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 12:42:51 by angmarqu          #+#    #+#             */
/*   Updated: 2026/12/10 13:12:49 by angmarqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include "libft.h"

static int	add_number(char *str, t_data *d)
{
	long	nb;
	t_node	*node;

	if (!is_number(str))
		return (1);
	nb = ft_atol(str);
	if (nb > INT_MAX || nb < INT_MIN || has_duplicate(&d->a, nb))
		return (1);
	node = new_node((int)nb);
	if (!node)
		return (1);
	stack_add_bottom(&d->a, node);
	return (0);
}

static int	add_words(char *arg, t_data *d)
{
	char	**words;
	int		err;
	int		j;

	words = ft_split(arg, ' ');
	err = words == NULL || words[0] == NULL;
	j = 0;
	while ((!err) && (words[j]))
	{
		if (add_number(words[j], d))
			err = 1;
		j++;
	}
	free_split(words);
	return (err);
}

int	parse_args(int argc, char **argv, t_data *d)
{
	int	i;

	i = 1;
	while (i < argc)
	{
		if (!(argv[i][0] == '-' && argv[i][1] == '-'))
		{
			if (add_words(argv[i], d) == 1)
				return (1);
		}
		i++;
	}
	return (0);
}
