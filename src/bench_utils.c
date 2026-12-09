/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: angmarqu <angmarqu@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 12:42:04 by angmarqu          #+#    #+#             */
/*   Updated: 2026/12/09 12:42:04 by angmarqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

char	*strategy_name(int s)
{
	if (s == STRATEGY_SIMPLE)
		return ("Simple");
	if (s == STRATEGY_MEDIUM)
		return ("Medium");
	if (s == STRATEGY_COMPLEX)
		return ("Complex");
	return ("Adaptive");
}

char	*complexity(int s)
{
	if (s == STRATEGY_SIMPLE)
		return ("O(n²)");
	if (s == STRATEGY_MEDIUM)
		return ("O(n√n)");
	return ("O(n log n)");
}
