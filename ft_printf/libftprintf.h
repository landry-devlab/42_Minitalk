/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   libftprintf.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: llarrive <llarrive@student.42vienna.c      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 10:02:11 by llarrive          #+#    #+#             */
/*   Updated: 2025/10/28 15:01:37 by llarrive         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LIBFTPRINTF_H
# define LIBFTPRINTF_H

# include <unistd.h>
# include <stdarg.h>

int	ft_isconverschar(char c);
int	ft_ct_printchar(char c, int count);
int	ft_ct_printstr(char *str, int count);
int	ft_ct_printPTRbase(size_t nb, int count, char *base);
int	ft_printptr(size_t nb, int count, char *base);
int	ft_prtbase(int nb, int count, char *base);
int	ft_ct_printnbr10(int n, int count);
int	ft_printf(const char *txt, ...);

#endif
