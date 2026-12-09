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
	ft_putstr_fd("%\n", 2);
}

static void	print_strategy(t_data *d)
{
	int	s;

	s = d->strategy;
	if (s == STRATEGY_ADAPTIVE)
		s = d->used;
	ft_putstr_fd("[bench] strategy:  ", 2);
	ft_putstr_fd(strategy_name(d->strategy), 2);
	ft_putstr_fd(" / ", 2);
	ft_putstr_fd(complexity(s), 2);
	ft_putchar_fd('\n', 2);
}

static void	fill_names(char **names)
{
	names[OP_SA] = "sa";
	names[OP_SB] = "sb";
	names[OP_SS] = "ss";
	names[OP_PA] = "pa";
	names[OP_PB] = "pb";
	names[OP_RA] = "ra";
	names[OP_RB] = "rb";
	names[OP_RR] = "rr";
	names[OP_RRA] = "rra";
	names[OP_RRB] = "rrb";
	names[OP_RRR] = "rrr";
}

static void	print_ops(t_data *d)
{
	char	*names[OP_COUNT];
	int		i;

	fill_names(names);
	ft_putstr_fd("[bench] total_ops:  ", 2);
	ft_putnbr_fd(d->total, 2);
	ft_putstr_fd("\n[bench] ", 2);
	i = 0;
	while (i < OP_COUNT)
	{
		ft_putstr_fd(names[i], 2);
		ft_putstr_fd(":  ", 2);
		ft_putnbr_fd(d->ops[i], 2);
		if (i == OP_PB)
			ft_putstr_fd("\n[bench] ", 2);
		else if (i < OP_COUNT - 1)
			ft_putstr_fd("  ", 2);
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
