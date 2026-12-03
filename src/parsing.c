/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: angmarqu <angmarqu@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 12:29:14 by angmarqu          #+#    #+#             */
/*   Updated: 2026/12/03 11:59:44 by angmarqu         ###   ########.fr       */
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

/* TODO: validar e converter os argumentos numericos. */
int	parse_args(int argc, char **argv, t_data *d)
{
	int	i;

	i = 0;
	if (argv[i][1] == '--')
		argv++;

	return (0);
}

/* TODO: interpretar as flags de estrategia e de benchmark. */
int	parse_flags(int argc, char **argv, t_data *d)
{
	(void)argc;
	(void)argv;
	(void)d;
	return (0);
}
