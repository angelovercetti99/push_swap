/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   positions.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: angmarqu <angmarqu@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 14:22:56 by angmarqu          #+#    #+#             */
/*   Updated: 2026/12/05 12:18:59 by angmarqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* TODO: atribuir a cada valor a posicao final, de 0 ate n - 1. */
void	assign_positions(t_data *d)
{
	t_node	*current;
	t_node	*other;
	int		count;

	current = d->a.top;
	while (current)
	{
		count = 0;
		other = d->a.top;
		while (other)
		{
			if (other->value < current->value)
				count++;
			other = other->next;
		}
		current->index = count;
		current = current->next;
	}
}
