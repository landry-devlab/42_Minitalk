/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_base.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: llarrive <llarrive@student.42vienna.c      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 14:03:38 by llarrive          #+#    #+#             */
/*   Updated: 2025/10/28 14:16:57 by llarrive         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libftprintf.h"

int	ft_ct_printnbr10(int n, int count)
{
	char	c;

	if (n == -2147483648)
	{
		write(1, "-2147483648", 11);
		return (count + 11);
	}
	else
	{
		if (n < 0)
		{
			write(1, "-", 1);
			n = -n;
			count++;
		}
		if (n > 9)
			count = ft_ct_printnbr10((n / 10), count);
		c = '0' + n % 10;
		write(1, &c, 1);
		return (count + 1);
	}
}

int	ft_prtbase(int nb, int count, char *base)
{
	char			c;
	unsigned int	unsigned_nb;
	unsigned int	len_base;

	unsigned_nb = (unsigned int)nb;
	len_base = 0;
	while (base[len_base])
		len_base++;
	if (unsigned_nb >= len_base)
		count = ft_prtbase((unsigned_nb / len_base), count, base);
	c = base[unsigned_nb % len_base];
	write(1, &c, 1);
	return (count + 1);
}
