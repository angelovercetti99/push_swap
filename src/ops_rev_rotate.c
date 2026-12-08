/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops_rev_rotate.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sabsilva                                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 00:00:00 by sabsilva          #+#    #+#             */
/*   Updated: 2026/12/02 00:00:00 by sabsilva         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* Realiza uma rotação inversa da stack, do bottom para o top. */
static void	reverse_rotate_stack(t_stack *stack)
{
	t_node	*bottom_node;

	if (stack == NULL || stack->size < 2)
		return ;
	bottom_node = stack->bottom;
	stack->bottom = bottom_node->prev;
	stack->bottom->next = NULL;
	bottom_node->prev = NULL;
	bottom_node->next = stack->top;
	stack->top->prev = bottom_node;
	stack->top = bottom_node;
}

/* Trocar A ao contrario, levando o fundo para o topo. */
void	rra(t_data *d)
{
	if (d->a.size < 2)
		return ;
	reverse_rotate_stack(&d->a);
	d->ops[OP_RRA]++;
	d->total++;
	if (!d->silent)
		write(1, "rra\n", 4);
}

/* Trocar B ao contrario, levando o fundo para o topo. */
void	rrb(t_data *d)
{
	if (d->b.size < 2)
		return ;
	reverse_rotate_stack(&d->b);
	d->ops[OP_RRB]++;
	d->total++;
	if (!d->silent)
		write(1, "rrb\n", 4);
}

/* TODO: executar rra e rrb em simultaneo. */
void	rrr(t_data *d)
{
	int	changed;

	changed = 0;
	if (d->a.size >= 2)
	{
		reverse_rotate_stack(&d->a);
		changed = 1;
	}
	if (d->b.size >= 2)
	{
		reverse_rotate_stack(&d->b);
		changed = 1;
	}
	if (changed)
	{
		d->ops[OP_RRR]++;
		d->total++;
		if (!d->silent)
			write(1, "rrr\n", 4);
	}
}
