/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signal.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osarikay <osarikay@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/21 15:19:32 by agungor           #+#    #+#             */
/*   Updated: 2024/08/25 18:24:18 by osarikay         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <readline/readline.h>
#include <readline/history.h>

void	handler_sigint(int signal)
{
	(*get_mini())->exit_status = signal - 1;
	if ((*get_mini())->shell_status == 1)
	{
		printf("\n");
		rl_replace_line("", 0);
		rl_on_new_line();
		exit(0);
	}
	else if ((*get_mini())->shell_status == 5)
	{
		(*get_mini())->handle_heredoc = true;
	}
	else if ((*get_mini())->shell_status == 2)
	{
		printf("\n");
		rl_replace_line("", 0);
		rl_on_new_line();
	}
	else if ((*get_mini())->shell_status == 3)
	{
		printf("\n");
		rl_replace_line("", 0);
		rl_on_new_line();
		rl_redisplay();
	}
}

void	handler_sigquit(int signal)
{
	(*get_mini())->exit_status = 128 + signal;
	printf("Quit: %d\n", signal);
	rl_replace_line("", 0);
	rl_on_new_line();
}

void	signal_base(void)
{
	if ((*get_mini())->shell_status == 2)
		signal(SIGQUIT, handler_sigquit);
	else
		signal(SIGQUIT, SIG_IGN);
}
