/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putstr_fd.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sabsilva <sabsilva@student.42.fr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 11:02:41 by sabsilva       #+#    #+#             */
/*   Updated: 2026/11/16 12:11:36 by sabsilva         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_putstr_fd(char *s, int fd)
{
	if (s == NULL)
		return ;
	write(fd, s, ft_strlen(s));
}
// int	main(void)
// {
// 	ft_putstr_fd("Ola, tudo bem?!\n", 1);
// 	ft_putstr_fd("Mensagem de erro\n", 2);
// 	ft_putstr_fd(NULL, 1);
// 	return (0);
// }