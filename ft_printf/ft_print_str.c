/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_str.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: llarrive <llarrive@student.42vienna.c      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 14:12:28 by llarrive          #+#    #+#             */
/*   Updated: 2025/10/28 14:24:21 by llarrive         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libftprintf.h"

int	ft_ct_printchar(char c, int count)
{
	write(1, &c, 1);
	return (count + 1);
}

int	ft_isconverschar(char c)
{
	char	*set;
	int		i;

	set = "cspdiuxX";
	i = 0;
	while (set[i])
	{
		if (c == set[i])
			return (1);
		i++;
	}
	return (0);
}

int	ft_ct_printstr(char *str, int count)
{
	size_t	i;

	if (!str)
	{
		write(1, "(null)", 6);
		return (count + 6);
	}
	i = 0;
	while (str[i])
	{
		write(1, &str[i], 1);
		i++;
		count++;
	}
	return (count);
}
