/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sabsilva                                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 00:00:00 by sabsilva          #+#    #+#             */
/*   Updated: 2026/12/02 00:00:00 by sabsilva         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include "libft.h"

static void	print_disorder(t_data *d)
{
	int	n;

	n = d->disorder * 10000 + 0.5;
	ft_putstr_fd("[bench] disorder:  ", 2);
	ft_putnbr_fd(n / 100, 2);
	ft_putchar_fd('.', 2);
	if (n % 100 < 10)
		ft_putchar_fd('0', 2);
	ft_putnbr_fd(n % 100, 2);
	ft_putchar_fd('%', 2);
	ft_putchar_fd('\n', 2);
}
static char	*strategy_name(int s)
{
	if (s == STRATEGY_SIMPLE)
		return ("Simple");
	if (s == STRATEGY_MEDIUM)
		return ("Medium");
	if (s == STRATEGY_COMPLEX)
		return ("Complex");
	return ("Adaptive");
}
static char	*complexity(int s)
{
	if (s == STRATEGY_SIMPLE)
		return ("O(n²)");
	if (s == STRATEGY_MEDIUM)
		return ("O(n√n)");
	else
		return ("O(n log n)");
}

static void	print_strategy(t_data *d)
{
	int s;

	s = d->strategy;
	if (s == STRATEGY_ADAPTIVE)
		s = d->used;
	ft_putstr_fd("[bench] strategy:  ", 2);
	ft_putstr_fd(strategy_name(d->strategy) ,2);
	ft_putstr_fd(" / ", 2);
	ft_putstr_fd(complexity(s), 2);
	ft_putchar_fd('\n', 2);
}

static void	print_ops(t_data *d)
{
	char	*names[11];
	int		i;

	names[0] = "sa";
	names[1] = "sb";
	names[2] = "ss";
	names[3] = "pa";
	names[4] = "pb";
	names[5] = "ra";
	names[6] = "rb";
	names[7] = "rr";
	names[8] = "rra";
	names[9] = "rrb";
	names[10] = "rrr";
	i = 0;

	ft_putstr_fd("[bench] total_ops: ", 2);
	ft_putnbr_fd(d->total, 2);
	ft_putchar_fd('\n', 2);
	ft_putstr_fd("[bench] ", 2);
	while (i < OP_COUNT)
	{
		ft_putstr_fd(names[i], 2);
		ft_putstr_fd(":  ", 2);
		ft_putnbr_fd(d->ops[i], 2);
		ft_putstr_fd("  ", 2);
		if (i == 4)
		{
			ft_putchar_fd('\n', 2);
			ft_putstr_fd("[bench] ", 2);
		}
		i++;
	}
	ft_putchar_fd('\n', 2);
}

void	print_bench(t_data *d)
{
	print_disorder(d);
	print_strategy(d);
	print_ops(d);
}
