/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: angmarqu <angmarqu@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 12:29:14 by angmarqu          #+#    #+#             */
/*   Updated: 2026/12/04 12:34:40 by angmarqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include "libft.h"

int	is_number(char *str)
{
	int	i;

	i = 0;
	if (str[0] == '-' || str[0] == '+')
		i++;
	if (str[i] == '\0')
		return (0);
	while (str[i] != '\0')
	{
		if (!ft_isdigit(str[i]))
			return (0);
		i++;
	}
	return (1);
}

long	ft_atol(const char *str)
{
	long	nb;
	int		sign;
	int		i;

	nb = 0;
	sign = 1;
	i = 0;
	if (str[i] == '-' || str[i] == '+')
	{
		if (str[i] == '-')
			sign = -1;
		i++;
	}
	while (str[i])
	{
		nb = nb * 10 + str[i] - '0';
		if (nb > (long)INT_MAX + 1)
			return (nb * sign);
		i++;
	}
	return (nb * sign);
}

int	has_duplicate(t_stack *a, int nb)
{
	t_node	*current;

	current = a->top;
	while (current != NULL)
	{
		if (current->value == nb)
			return (1);
		current = current->next;
	}
	return (0);
}

int	parse_args(int argc, char **argv, t_data *d)
{
	int		i;
	long	nb;
	t_node	*node;

	i = 1;
	while (i < argc)
	{
		if (argv[i][0] == '-' && argv[i][1] == '-')
		{
			i++;
			continue ;
		}
		if (!is_number(argv[i]))
			return (1);
		nb = ft_atol(argv[i]);
		if (nb > INT_MAX || nb < INT_MIN || has_duplicate(&d->a, nb))
			return (1);
		node = new_node((int)nb);
		if (!node)
			return (1);
		stack_add_bottom(&d->a, node);
		i++;
	}
	return (0);
}

int	parse_flags(int argc, char **argv, t_data *d)
{
	int	i;
	int selectors;

	d->strategy = STRATEGY_ADAPTIVE;
	d->bench = 0;
	selectors = 0;
	i = 1;
	while (i < argc)
	{
		if (ft_strncmp(argv[i], "--", 2))
		{
			i++;
			continue;
		}
		if (!ft_strncmp(argv[i], "--bench", 8))
		{
			d->bench = 1;
			i++;
			continue;
		}
		if (!ft_strncmp(argv[i], "--simple", 9))
		{
			d->strategy = STRATEGY_SIMPLE;
			selectors++;
			i++;
			continue;
		}
		if (!ft_strncmp(argv[i], "--medium", 9))
		{
			d->strategy = STRATEGY_MEDIUM;
			selectors++;
			i++;
			continue;
		}
		if (!ft_strncmp(argv[i], "--complex", 10))
		{
			d->strategy = STRATEGY_COMPLEX;
			selectors++;
			i++;
			continue;
		}
		if (!ft_strncmp(argv[i], "--adaptive", 11))
		{
			d->strategy = STRATEGY_ADAPTIVE;
			selectors++;
			i++;
			continue;
		}
		return (1);
	}
	if (selectors > 1)
		return (1);
	return (0);
}
