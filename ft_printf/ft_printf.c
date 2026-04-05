/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: llarrive <llarrive@student.42vienna.c      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 10:05:08 by llarrive          #+#    #+#             */
/*   Updated: 2025/10/28 14:27:58 by llarrive         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libftprintf.h"

static int	ft_count_print_conv(const char c, va_list *args, int count)
{
	if (c == 'c')
		return (ft_ct_printchar(va_arg(*args, int), count));
	else if (c == 's')
		return (ft_ct_printstr(va_arg(*args, char *), count));
	else if (c == 'd' || c == 'i')
		return (ft_ct_printnbr10(va_arg(*args, int), count));
	else if (c == 'u')
		return (ft_prtbase(va_arg(*args, int), count, "0123456789"));
	else if (c == 'x')
		return (ft_prtbase(va_arg(*args, int), count, "0123456789abcdef"));
	else if (c == 'p')
		return (ft_printptr(va_arg(*args, size_t), count, "0123456789abcdef"));
	else if (c == 'X')
		return (ft_prtbase(va_arg(*args, int), count, "0123456789ABCDEF"));
	else
	{
		return (-1);
	}
}

int	ft_printf(const char *txt, ...)
{
	va_list	args;
	int		i;
	int		count;

	if (!txt)
		return (0);
	va_start(args, txt);
	i = 0;
	count = 0;
	while (txt[i])
	{
		if (txt[i] != '%')
			count = ft_ct_printchar(txt[i], count);
		else if (txt[i] == '%' && ft_isconverschar(txt[i + 1]))
			count = ft_count_print_conv(txt[++i], &args, count);
		else if (txt[i] == '%' && txt[i + 1] == '%')
			count = ft_ct_printchar(txt[++i], count);
		else
			return (-1);
		i++;
	}
	va_end(args);
	return (count);
}
