/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_complex.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: angmarqu <angmarqu@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 14:22:56 by angmarqu          #+#    #+#             */
/*   Updated: 2026/12/07 14:32:29 by angmarqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	get_bit(int index, int bit)
{
	return ((index >> bit) & 1);
}

void	sort_complex(t_data *d)
{
	int	bit;
	int	size;

	if (d->a.size <= 5)
		sort_small(d);
	if (is_sorted(&d->a))
		return ;
	bit = 0;
	while (!is_sorted(&d->a))
	{
		size = d->a.size;
		while (size--)
		{
			if (get_bit(d->a.top->index, bit) == 0)
				pb(d);
			else
				ra(d);
		}
		while (d->b.size)
			pa(d);
		bit++;
	}
}
