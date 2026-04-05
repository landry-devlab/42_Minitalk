/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: llarrive <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/28 18:02:14 by llarrive          #+#    #+#             */
/*   Updated: 2026/04/03 10:38:23 by llarrive         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

volatile sig_atomic_t	g_ack_received;

static void	handler(int sig)
{
	if (sig == SIGUSR2)
		g_ack_received = 2;
	else if (sig == SIGUSR1 && g_ack_received != 2)
		g_ack_received = 1;
}

static int	ft_send_length(int pid_server, size_t len_str)
{
	int	i;
	int	bit;
	int	timeout;

	i = 31;
	while (i >= 0)
	{
		bit = (len_str >> i) & 1;
		g_ack_received = 0;
		if (((bit == 0) && (kill(pid_server, SIGUSR1) == -1))
			|| ((bit == 1) && (kill(pid_server, SIGUSR2) == -1)))
			return (-1);
		timeout = 0;
		while (g_ack_received == 0)
		{
			usleep(100);
			if (++timeout > 20000)
			{
				write(1, "Timeout - ", 10);
				return (-1);
			}
		}
		i--;
	}
	return (0);
}

static int	ft_send_char(int pid_server, unsigned char c)
{
	int	i;
	int	bit;
	int	timeout;

	i = 7;
	while (i >= 0)
	{
		bit = (c >> i) & 1;
		g_ack_received = 0;
		if (((bit == 0) && (kill(pid_server, SIGUSR1) == -1))
			|| ((bit == 1) && (kill(pid_server, SIGUSR2) == -1)))
			return (-1);
		timeout = 0;
		while (g_ack_received == 0)
		{
			usleep(100);
			if (++timeout > 20000)
			{
				write(1, "Timeout - ", 10);
				return (-1);
			}
		}
		i--;
	}
	return (0);
}

static int	ft_send_message(int pid_server, char *str)
{
	size_t			i;
	size_t			len_str;
	unsigned char 	*msg;

	len_str = ft_strlen(str);
	if (ft_send_length(pid_server, len_str) != 0)
		return (-1);
	i = 0;
	msg = (unsigned char *)str;
	while (msg[i])
	{
		if (ft_send_char(pid_server, msg[i]) != 0)
			return (-1);
		i++;
	}
	if (ft_send_char(pid_server, '\0') != 0)
		return (-1);
	i = 0;
	while (g_ack_received != 2)
	{
		usleep(100);
		if (++i > 10000 + (50 * len_str))
			return (-2);
	}
	return (0);
}

int	main(int ac, char **av)
{
	int	pid_server;
	int	sending_conf;
	int	i;

	if (ac != 3)
		return (ft_printf("Inputs are wrong\n", -1));
	i = 0;
	while (av[1][i])
	{
		if ((av[1][i] < '0' || '9' < av[1][i]))
			return (ft_printf("PID number is not correct\n"), -1);
		i++;
	}
	pid_server = ft_atoi(av[1]);
	if (pid_server == 0 || pid_server > 2147483647)
		return (ft_printf("PID number is not correct\n"), -1);
	g_ack_received = 0;
	signal(SIGUSR1, handler);
	signal(SIGUSR2, handler);
	sending_conf = ft_send_message(pid_server, av[2]);
	if (sending_conf == 0)
		return (ft_printf(">> Message received <<\n"), 0);
	else
		return (ft_printf("Error PID or error sending message\n"), -1);
}
