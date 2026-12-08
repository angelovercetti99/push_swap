/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops_swap_push.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sabsilva                                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 00:00:00 by sabsilva          #+#    #+#             */
/*   Updated: 2026/12/02 00:00:00 by sabsilva         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* TODO: trocar os dois primeiros nos da pilha A, se existirem. */
void	sa(t_data *d)
{
	if (d->a.size < 2)
		return ;
	swap_stack(&d->a);
	d->ops[OP_SA]++;
	d->total++;
	if (!d->silent)
		write(1, "sa\n", 3);
}

/* TODO: trocar os dois primeiros nos da pilha B, se existirem. */
void	sb(t_data *d)
{
	if (d->b.size < 2)
		return ;
	swap_stack(&d->b);
	d->ops[OP_SB]++;
	d->total++;
	if (!d->silent)
		write(1, "sb\n", 3);
}

/* TODO: executar sa e sb em simultaneo. */
void	ss(t_data *d)
{
	int	changed;

	changed = 0;
	if (d->a.size >= 2)
	{
		swap_stack(&d->a);
		changed = 1;
	}
	if (d->b.size >= 2)
	{
		swap_stack(&d->b);
		changed = 1;
	}
	if (changed)
	{
		d->ops[OP_SS]++;
		d->total++;
		if (!d->silent)
			write(1, "ss\n", 3);
	}
}

/* TODO: mover o no do topo de B para o topo de A. */
void	pa(t_data *d)
{
	t_node	*node_to_move;

	if (d->b.size == 0)
		return ;
	node_to_move = d->b.top;
	d->b.top = node_to_move->next;
	if (d->b.top)
		d->b.top->prev = NULL;
	else
		d->b.bottom = NULL;
	node_to_move->next = d->a.top;
	if (d->a.top)
		d->a.top->prev = node_to_move;
	d->a.top = node_to_move;
	if (d->a.size == 0)
		d->a.bottom = node_to_move;
	d->a.size++;
	d->b.size--;
	d->ops[OP_PA]++;
	d->total++;
	if (!d->silent)
		write(1, "pa\n", 3);
}

/* TODO: mover o no do topo de A para o topo de B. */
void	pb(t_data *d)
{
	(void)d;
}
