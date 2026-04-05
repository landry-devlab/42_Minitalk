/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_ptr.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: llarrive <llarrive@student.42vienna.c      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 14:04:25 by llarrive          #+#    #+#             */
/*   Updated: 2025/10/28 14:23:24 by llarrive         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libftprintf.h"

int	ft_ct_printptrbase(size_t nb, int count, char *base)
{
	char	c;
	size_t	unsigned_nb;
	size_t	len_base;

	unsigned_nb = (size_t)nb;
	len_base = 0;
	while (base[len_base])
		len_base++;
	if (unsigned_nb >= len_base)
		count = ft_ct_printptrbase((unsigned_nb / len_base), count, base);
	c = base[unsigned_nb % len_base];
	write(1, &c, 1);
	return (count + 1);
}

int	ft_printptr(size_t nb, int count, char *base)
{
	if (!nb)
	{
		write(1, "(nil)", 5);
		return (count + 5);
	}
	count = ft_ct_printstr("0x", count);
	count = ft_ct_printptrbase(nb, count, base);
	return (count);
}
