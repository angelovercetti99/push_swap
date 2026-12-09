/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_adaptive.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: angmarqu <angmarqu@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 14:22:56 by angmarqu          #+#    #+#             */
/*   Updated: 2026/12/09 14:07:30 by angmarqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	sort_adaptive(t_data *d)
{
	if (d->a.size <= 5)
	{
		d->used = STRATEGY_SIMPLE;
		sort_small(d);
		return ;
	}
	if (d->disorder < 0.2)
	{
		d->used = STRATEGY_SIMPLE;
		sort_simple(d);
	}
	else if (d->disorder < 0.5)
	{
		d->used = STRATEGY_MEDIUM;
		sort_medium(d);
	}
	else
	{
		d->used = STRATEGY_COMPLEX;
		sort_complex(d);
	}
}
