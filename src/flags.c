/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   flags.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: angmarqu <angmarqu@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 13:37:40 by angmarqu          #+#    #+#             */
/*   Updated: 2026/12/04 13:37:40 by angmarqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include "libft.h"

int	get_strategy(char *arg)
{
	if (!ft_strncmp(arg, "--simple", 9))
		return (STRATEGY_SIMPLE);
	if (!ft_strncmp(arg, "--medium", 9))
		return (STRATEGY_MEDIUM);
	if (!ft_strncmp(arg, "--complex", 10))
		return (STRATEGY_COMPLEX);
	if (!ft_strncmp(arg, "--adaptive", 11))
		return (STRATEGY_ADAPTIVE);
	return (-1);
}

int	parse_flags(int argc, char **argv, t_data *d)
{
	int	i;
	int	selectors;
	int	strategy;

	d->strategy = STRATEGY_ADAPTIVE;
	d->bench = 0;
	selectors = 0;
	i = 1;
	while (i < argc)
	{
		strategy = get_strategy(argv[i]);
		if (strategy != -1)
		{
			d->strategy = strategy;
			selectors++;
		}
		else if (!ft_strncmp(argv[i], "--bench", 8))
			d->bench = 1;
		else if (!ft_strncmp(argv[i], "--", 2))
			return (1);
		i++;
	}
	if (selectors > 1)
		return (1);
	return (0);
}
