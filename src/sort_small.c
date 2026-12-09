/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_small.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: angmarqu <angmarqu@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 13:53:03 by angmarqu          #+#    #+#             */
/*   Updated: 2026/12/09 14:31:53 by angmarqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	sort_three(t_data *d)
{
	int	a;
	int	b;
	int	c;

	a = d->a.top->index;
	b = d->a.top->next->index;
	c = d->a.bottom->index;
	if (a > b && a > c)
		ra(d);
	else if (b > a && b > c)
		rra(d);
	if (d->a.top->index > d->a.top->next->index)
		sa(d);
}

static	int	find_min_pos(t_stack *a)
{
	t_node	*current;
	int		pos;
	int		i;
	int		min;

	current = a->top;
	pos = 0;
	i = 0;
	min = current->index;
	while (current != NULL)
	{
		if (current->index < min)
		{
			min = current->index;
			pos = i;
		}
		current = current->next;
		i++;
	}
	return (pos);
}

static void	push_min(t_data *d)
{
	int	pos;

	pos = find_min_pos(&d->a);
	if (pos <= d->a.size / 2)
	{
		while (pos > 0)
		{
			ra(d);
			pos--;
		}
	}
	else
	{
		while (pos < d->a.size)
		{
			rra(d);
			pos++;
		}
	}
	pb(d);
}

void	sort_small(t_data *d)
{
	if (is_sorted(&d->a))
		return ;
	if (d->a.size == 2)
	{
		sa(d);
		return ;
	}
	while (d->a.size > 3)
		push_min(d);
	sort_three(d);
	while (d->b.size > 0)
		pa(d);
}
