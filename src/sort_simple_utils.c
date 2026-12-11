/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_simple_utils.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: angmarqu <angmarqu@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 11:36:37 by angmarqu          #+#    #+#             */
/*   Updated: 2026/12/10 11:41:50 by angmarqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	rotate_a_to(t_data *d, int pos)
{
	int	size;

	size = d->a.size;
	if (pos <= size / 2)
	{
		while (pos > 0)
		{
			ra(d);
			pos--;
		}
	}
	else
	{
		while (pos < size)
		{
			rra(d);
			pos++;
		}
	}
}

void	rotate_b_to(t_data *d, int pos)
{
	int	size;

	size = d->b.size;
	if (pos <= size / 2)
	{
		while (pos > 0)
		{
			rb(d);
			pos--;
		}
	}
	else
	{
		while (pos < size)
		{
			rrb(d);
			pos++;
		}
	}
}
