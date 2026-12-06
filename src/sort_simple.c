/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_simple.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: angmarqu <angmarqu@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 14:22:56 by angmarqu          #+#    #+#             */
/*   Updated: 2026/12/06 15:02:43 by angmarqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	find_position(t_stack *a, int target)
{
	t_node	*current;
	int		pos;

	current = a->top;
	pos = 0;
	while (current != NULL)
	{
		if (current->index == target)
			return (pos);
		current = current->next;
		pos++;
	}
	return (-1);
}

static void	move_to_top(t_data *d, int pos)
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

void	sort_simple(t_data *d)
{
	int	pos;
	int	target;

	if (is_sorted(&d->a))
		return ;
	target = 0;
	while (d->a.top != NULL)
	{
		pos = find_position(&d->a, target);
		move_to_top(d, pos);
		pb(d);
		target++;
	}
	while (d->b.top != NULL)
		pa(d);
}
