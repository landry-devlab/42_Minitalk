/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minitalk.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: llarrive <llarrive@student.42vienna.c      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/28 10:13:29 by llarrive          #+#    #+#             */
/*   Updated: 2026/04/03 09:12:47 by llarrive         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINITALK_H
# define MINITALK_H

# include "ft_printf/libftprintf.h"
# include "libft/libft.h"
# include <unistd.h>
# include <signal.h>
# include <stdlib.h>

typedef struct s_sig
{
	volatile sig_atomic_t	g_len;
	volatile sig_atomic_t	g_count_len;
	volatile sig_atomic_t	g_char;
	volatile sig_atomic_t	g_count_c;
	volatile sig_atomic_t	g_flag;
	volatile sig_atomic_t	g_pid;
	volatile sig_atomic_t	g_i;
}	t_sig;

#endif
