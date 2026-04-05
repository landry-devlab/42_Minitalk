/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: llarrive <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/28 18:03:13 by llarrive          #+#    #+#             */
/*   Updated: 2026/04/03 09:13:28 by llarrive         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

t_sig	g_sig;

static void	handler(int sig, siginfo_t *sender, void *context)
{
	(void)context;
	if (g_sig.g_pid == 0)
		g_sig.g_pid = sender->si_pid;
	if (g_sig.g_pid != sender->si_pid)
		return ;
	if (g_sig.g_count_len < 32)
	{
		if (sig == SIGUSR2)
			g_sig.g_len |= (1 << (31 - g_sig.g_count_len));
		g_sig.g_count_len++;
	}
	else
	{
		if (sig == SIGUSR2)
			g_sig.g_char |= (1 << (7 - g_sig.g_count_c));
		g_sig.g_count_c++;
		if (g_sig.g_count_c == 8)
		{
			g_sig.g_flag = 1;
			g_sig.g_count_c = 0;
		}
	}
	if (kill(g_sig.g_pid, SIGUSR1) == -1)
		write(1, ">>> warning - error sending ack signal <<<\n", 38);
}

static void	ft_reset_msg(char **msg)
{
	free(*msg);
	*msg = NULL;
	if (kill(g_sig.g_pid, SIGUSR2) == -1)
		ft_printf(">>> warning - error sending ack message <<<\n");
	g_sig.g_len = 0;
	g_sig.g_count_len = 0;
	g_sig.g_char = 0;
	g_sig.g_count_c = 0;
	g_sig.g_flag = 0;
	g_sig.g_pid = 0;
	g_sig.g_i = 0;
}

static void	ft_treat_msg(char **msg)
{
	char	c;

	c = g_sig.g_char;
	g_sig.g_char = 0;
	g_sig.g_flag = 0;
	if (!(*msg))
	{
		*msg = malloc(sizeof(char) * (g_sig.g_len + 1));
		if (!(*msg))
		{
			write(1, "Error malloc - Exit\n", 20);
			exit(EXIT_FAILURE);
		}
		ft_memset(*msg, 0, g_sig.g_len + 1);
	}
	if (g_sig.g_i < g_sig.g_len + 1)
	{
		(*msg)[g_sig.g_i] = c;
		g_sig.g_i++;
	}
	if (c == '\0')
	{
		ft_printf("Received message from %d : %s\n", g_sig.g_pid, *msg);
		ft_reset_msg(msg);
	}
}

int	main(void)
{
	struct sigaction	action;
	char				*msg;

	msg = NULL;
	action.sa_sigaction = handler;
	sigemptyset(&action.sa_mask);
	sigaddset(&action.sa_mask, SIGUSR1);
	sigaddset(&action.sa_mask, SIGUSR2);
	action.sa_flags = SA_SIGINFO;
	ft_printf("Server PID = %d\n", getpid());
	if (sigaction(SIGUSR1, &action, NULL) == -1
		|| sigaction(SIGUSR2, &action, NULL) == -1)
	{
		ft_printf("Sigaction Failure\n");
		return (-1);
	}
	while (1)
	{
		pause();
		if (g_sig.g_flag == 1)
			ft_treat_msg(&msg);
	}
	return (0);
}
