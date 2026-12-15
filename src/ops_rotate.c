/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops_rotate.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sabsilva                                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 00:00:00 by sabsilva          #+#    #+#             */
/*   Updated: 2026/12/02 00:00:00 by sabsilva         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* Move o topo de A para o fundo */
/*utilizamos rotate_stack para realizar a rotação das stacks*/
void	ra(t_data *d)
{
	if (d->a.size < 2)
		return ;
	rotate_stack(&d->a);
	d->ops[OP_RA]++;
	d->total++;
	if (!d->silent)
		write(1, "ra\n", 3);
}

/* Move o topo de B para o fundo */
void	rb(t_data *d)
{
	if (d->b.size < 2)
		return ;
	rotate_stack(&d->b);
	d->ops[OP_RB]++;
	d->total++;
	if (!d->silent)
		write(1, "rb\n", 3);
}

/* Move os tops de A e B para o fundo */
void	rr(t_data *d)
{
	int	changed;

	changed = 0;
	if (d->a.size >= 2)
	{
		rotate_stack(&d->a);
		changed = 1;
	}
	if (d->b.size >= 2)
	{
		rotate_stack(&d->b);
		changed = 1;
	}
	if (changed)
	{
		d->ops[OP_RR]++;
		d->total++;
		if (!d->silent)
			write(1, "rr\n", 3);
	}
}
