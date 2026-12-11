/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: angmarqu <angmarqu@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 14:22:56 by angmarqu          #+#    #+#             */
/*   Updated: 2026/12/08 17:22:41 by angmarqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <unistd.h>
# include <stdlib.h>
# include <limits.h>

typedef struct s_node
{
	int				value;
	int				index;
	struct s_node	*next;
	struct s_node	*prev;
}	t_node;

typedef struct s_stack
{
	t_node	*top;
	t_node	*bottom;
	int		size;
}	t_stack;

typedef enum e_operation
{
	OP_SA,
	OP_SB,
	OP_SS,
	OP_PA,
	OP_PB,
	OP_RA,
	OP_RB,
	OP_RR,
	OP_RRA,
	OP_RRB,
	OP_RRR,
	OP_COUNT
}	t_operation;

typedef enum e_strategy
{
	STRATEGY_ADAPTIVE,
	STRATEGY_SIMPLE,
	STRATEGY_MEDIUM,
	STRATEGY_COMPLEX
}	t_strategy;

typedef struct s_data
{
	t_stack	a;
	t_stack	b;
	int		ops[11];
	int		total;
	int		silent;
	int		bench;
	int		strategy;
	int		used;
	double	disorder;
}	t_data;

/* parsing.c */
int		is_number(char *str);
long	ft_atol(const char *str);
int		has_duplicate(t_stack *a, int nb);
int		parse_flags(int argc, char **argv, t_data *d);
int		get_strategy(char *arg);

/* parse_args.c */
int		parse_args(int argc, char **argv, t_data *d);

/* node_utils.c */
t_node	*new_node(int value);
void	stack_add_bottom(t_stack *stack, t_node *node);
void	free_split(char **words);

/* positions.c */
void	assign_positions(t_data *d);

/* disorder.c */
double	compute_disorder(t_data *d);

/* sort_simple.c */
void	sort_simple(t_data *d);

/* sort_simple_utils.c */
void	rotate_a_to(t_data *d, int pos);
void	rotate_b_to(t_data *d, int pos);

/* sort_complex.c - Angelo */
void	sort_complex(t_data *d);

/* ops_swap_push.c - Sabrina */
void	sa(t_data *d);
void	sb(t_data *d);
void	ss(t_data *d);
void	pa(t_data *d);
void	pb(t_data *d);

/* ops_rotate.c - Sabrina */
void	ra(t_data *d);
void	rb(t_data *d);
void	rr(t_data *d);

/* ops_rev_rotate.c - Sabrina */
void	rra(t_data *d);
void	rrb(t_data *d);
void	rrr(t_data *d);

/* list_utils.c - Sabrina */
int		stack_size(t_stack *stack);
int		is_sorted(t_stack *stack);
void	free_stack(t_stack *stack);
void	swap_stack(t_stack *stack);
void	rotate_stack(t_stack *stack);

/* sort_medium.c - Sabrina */
void	sort_medium(t_data *d);

/* bench.c */
void	print_bench(t_data *d);

/* bench_utils.c */
char	*strategy_name(int s);
char	*complexity(int s);

/* sort_small.c */
void	sort_small(t_data *d);

/* sort_adaptive.c */
void	sort_adaptive(t_data *d);

#endif
