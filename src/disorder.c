/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   disorder.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: angmarqu <angmarqu@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 14:22:56 by angmarqu          #+#    #+#             */
/*   Updated: 2026/12/06 12:10:30 by angmarqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

double	compute_disorder(t_data *d)
{
	t_node	*current;
	t_node	*other;
	int		mistakes;
	int		pairs;

	mistakes = 0;
	pairs = 0;
	current = d->a.top;
	while (current)
	{
		other = current->next;
		while (other)
		{
			pairs++;
			if (current->value > other->value)
				mistakes++;
			other = other->next;
		}
		current = current->next;
	}
	if (!pairs)
		return (0.0f);
	return ((double)mistakes / pairs);
}
