/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   list_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sabsilva                                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 00:00:00 by sabsilva          #+#    #+#             */
/*   Updated: 2026/12/02 00:00:00 by sabsilva         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
/* Retorna o tamanho da stack. */
/* O tempo é independente do número de nós. */
int	stack_size(t_stack *stack)
{
	if (stack == NULL)
		return (0);
	return (stack->size);
}

/* Retorna 1 se a stack estiver ordenada, 0 caso contrário. */
/* A função percorre a stack inteira. */
int	is_sorted(t_stack *stack)
{
	t_node	*current;

	if (stack == NULL || stack->top == NULL)
		return (1);
	current = stack->top;
	while (current != NULL)
	{
		if (current->index == -1)
			return (0);
		if (current->next != NULL
			&& current->index > current->next->index)
			return (0);
		current = current->next;
	}
	return (1);
}

/* Libertar a memória dos nós quando o programa termina. */
/* Também é usado para limpar a memória depois de um erro. */
void	free_stack(t_stack *stack)
{
	t_node	*current;
	t_node	*next;

	if (stack == NULL)
		return ;
	current = stack->top;
	while (current != NULL)
	{
		next = current->next;
		free(current);
		current = next;
	}
	stack->top = NULL;
	stack->bottom = NULL;
	stack->size = 0;
}

/* Troca os dois primeiros nós da stack.*/
void	swap_stack(t_stack *stack)
{
	t_node	*first;
	t_node	*second;

	if (stack == NULL || stack->size < 2)
		return ;
	first = stack->top;
	second = first->next;
	stack->top = second;
	first->next = second->next;
	second->next = first;
	second->prev = NULL;
	first->prev = second;
	if (first->next != NULL)
		first->next->prev = first;
	else
		stack->bottom = first;
}

/* É responsável por realizar a rotação da stack, */
/* movendo o nó do topo para o fundo. */
void	rotate_stack(t_stack *stack)
{
	t_node	*top_node;

	if (stack == NULL || stack->size < 2)
		return ;
	top_node = stack->top;
	stack->top = top_node->next;
	stack->top->prev = NULL;
	top_node->next = NULL;
	top_node->prev = stack->bottom;
	stack->bottom->next = top_node;
	stack->bottom = top_node;
}
