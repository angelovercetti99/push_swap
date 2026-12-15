/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_medium.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sabsilva                                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 00:00:00 by sabsilva          #+#    #+#             */
/*   Updated: 2026/12/02 00:00:00 by sabsilva         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* Usa aproximadamente a raiz quadrada dos elementos por chunk. */
/* Para 500+ elementos, 30 foi o valor mais eficiente nos testes. */
static int	get_chunk_size(int size)
{
	int	chunk_size;

	if (size <= 0)
		return (0);
	chunk_size = 1;
	while (chunk_size * chunk_size < size)
		chunk_size++;
	if (size >= 500)
		chunk_size = 30;
	return (chunk_size);
}

/* Se o indice pertence ao chunk, faz pb; caso contrario, faz ra. */
static void	push_chunk(t_data *d, int start, int end)
{
	int	to_check;

	to_check = d->a.size;
	while (to_check > 0)
	{
		if (d->a.top->index >= start
			&& d->a.top->index <= end)
			pb(d);
		else
			ra(d);
		to_check--;
	}
}

/* Procura a posicao do maior indice encontrado em B. */
static int	find_max_position(t_stack *stack)
{
	t_node	*current;
	int		max_index;
	int		max_pos;
	int		pos;

	current = stack->top;
	max_index = current->index;
	max_pos = 0;
	pos = 0;
	while (current != NULL)
	{
		if (current->index > max_index)
		{
			max_index = current->index;
			max_pos = pos;
		}
		current = current->next;
		pos++;
	}
	return (max_pos);
}

/* Leva o maior de B ao topo pelo caminho mais curto e faz pa. */
static void	push_max_to_a(t_data *d)
{
	int	pos;
	int	size;
	int	i;

	pos = find_max_position(&d->b);
	size = d->b.size;
	if (pos <= size / 2)
	{
		i = 0;
		while (i < pos)
		{
			rb(d);
			i++;
		}
	}
	else
	{
		i = 0;
		while (i < (size - pos))
		{
			rrb(d);
			i++;
		}
	}
	pa(d);
}

/* Divide A em chunks, envia para B e reconstroi A por ordem. */
void	sort_medium(t_data *d)
{
	int	size;
	int	chunk_size;
	int	start;
	int	end;

	if (d->a.size <= 5)
		sort_small(d);
	if (is_sorted(&d->a))
		return ;
	size = d->a.size;
	chunk_size = get_chunk_size(size);
	start = 0;
	end = chunk_size - 1;
	while (start < size)
	{
		push_chunk(d, start, end);
		start += chunk_size;
		end += chunk_size;
		if (end >= size)
			end = size - 1;
	}
	while (d->b.size > 0)
		push_max_to_a(d);
}
