/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_bzero.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sabsilva <sabsilva@student.42.fr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/13 13:11:32 by sabsilva       #+#    #+#             */
/*   Updated: 2026/12/09 15:11:36 by sabsilva         ###   ########.fr       */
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
