/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memcpy.c                                        :+:      :+:    :+:   */
/*                                                +#+#+#+#+#+   +#+           */
/*   By: sabsilva <sabsilva@student.42.fr>    +#+  +:+       +#+        */
/*                                                    +:+ +:+         +:+     */
/*   Created: 2026/10/14 12:06:02 by sabsilva       #+#    #+#             */
/*   Updated: 2026/11/21 17:31:10 by sabsilva         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memcpy(void *dest, const void *src, size_t n)
{
	unsigned char		*d;
	const unsigned char	*s;

	d = (unsigned char *)dest;
	s = (const unsigned char *)src;
	if (!d || !s)
		return (NULL);
	while (n--)
		*d++ = *s++;
	return (dest);
}
