/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: angmarqu <angmarqu@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 14:22:56 by angmarqu          #+#    #+#             */
/*   Updated: 2026/12/08 19:37:07 by angmarqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include "libft.h"

int	main(int argc, char **argv)
{
	t_data	d;

	if (argc < 2)
		return (0);
	ft_bzero(&d, sizeof(t_data));
	if (parse_args(argc, argv, &d) || parse_flags(argc, argv, &d))
	{
		free_stack(&d.a);
		write (2, "Error\n", 6);
		return (1);
	}
	assign_positions(&d);
	d.disorder = compute_disorder(&d);
	if (d.strategy == STRATEGY_SIMPLE)
		sort_simple(&d);
	else if (d.strategy == STRATEGY_MEDIUM)
		sort_medium(&d);
	else if (d.strategy == STRATEGY_COMPLEX)
		sort_complex(&d);
	else
		sort_adaptive(&d);
	if (d.bench == 1)
		print_bench(&d);
	free_stack(&d.a);
	return (0);
}
