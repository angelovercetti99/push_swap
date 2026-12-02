/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_bzero.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sabrinalima <sabrinalima@student.42.fr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/13 13:11:32 by sabrinalima       #+#    #+#             */
/*   Updated: 2026/11/10 12:08:22 by sabrinalima      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_bzero(void *s, size_t n)
{
	unsigned char	*ptr;
	size_t			counter;

	ptr = (unsigned char *)s;
	counter = 0;
	while (counter < n)
	{
		*ptr = 0;
		ptr++;
		counter++;
	}
}

/*
int	main(void)
{
	char s[] = "abcde";
	ft_bzero(s, 2);
	printf("%s\n", s);
	return (0);
}
*/
