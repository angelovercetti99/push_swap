/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: angmarqu <angmarqu@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 12:29:14 by angmarqu          #+#    #+#             */
/*   Updated: 2026/12/02 12:54:00 by angmarqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include "libft.h"

int	is_number(char *str)
{
	int	i;

	i = 0;
	if (str[0] == '-' || str[0] == '+')
		i++;
	if (str[i] == '\0')
		return (0);
	while (str[i] != '\0')
	{
		if (!ft_isdigit(str[i]))
			return (0);
		i++;
	}
	return (1);
}

/* TODO: validar e converter os argumentos numericos. */
int	parse_args(int argc, char **argv, t_data *d)
{
	(void)argc;
	(void)argv;
	(void)d;
	return (0);
}

/* TODO: interpretar as flags de estrategia e de benchmark. */
int	parse_flags(int argc, char **argv, t_data *d)
{
	(void)argc;
	(void)argv;
	(void)d;
	return (0);
}
