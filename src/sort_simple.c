/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_simple.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: angmarqu <angmarqu@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 14:22:56 by angmarqu          #+#    #+#             */
/*   Updated: 2026/12/10 12:33:43 by angmarqu         ###   ########.fr       */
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

static int	find_target(t_stack *b, int idx)
{
	t_node	*current;
	t_node	*best;
	t_node	*max;

	current = b->top;
	best = NULL;
	max = NULL;
	while (current != NULL)
	{
		if (current->index < idx
			&& (best == NULL || current->index > best->index))
			best = current;
		if (max == NULL || current->index > max->index)
			max = current;
		current = current->next;
	}
	if (best != NULL)
		return (find_position(b, best->index));
	if (max == NULL)
		return (0);
	return (find_position(b, max->index));
}

static int	cost(int pos, int size)
{
	if (pos <= size - pos)
		return (pos);
	return (size - pos);
}

static int	find_cheapest(t_data *d)
{
	t_node	*current;
	int		pos;
	int		price;
	int		best_price;
	int		best_idx;

	current = d->a.top;
	pos = 0;
	best_price = 0;
	best_idx = 0;
	while (current != NULL)
	{
		price = cost(pos, d->a.size)
			+ cost(find_target(&d->b, current->index), d->b.size);
		if (pos == 0 || price < best_price)
		{
			best_price = price;
			best_idx = current->index;
		}
		current = current->next;
		pos++;
	}
	return (best_idx);
}

void	sort_simple(t_data *d)
{
	int	idx;
	int	n;

	if (is_sorted(&d->a))
		return ;
	if (d->a.size <= 5)
	{
		sort_small(d);
		return ;
	}
	n = d->a.size;
	while (d->a.size > 0)
	{
		idx = find_cheapest(d);
		rotate_a_to(d, find_position(&d->a, idx));
		rotate_b_to(d, find_target(&d->b, idx));
		pb(d);
	}
	rotate_b_to(d, find_target(&d->b, n));
	while (d->b.size > 0)
		pa(d);
}
