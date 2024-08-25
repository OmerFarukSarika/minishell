/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agungor <agungor@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/27 23:21:42 by osarikay          #+#    #+#             */
/*   Updated: 2024/08/25 22:33:50 by agungor          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <stdio.h>
#include <stdlib.h>
#include <readline/readline.h>
#include <readline/history.h>
#include <signal.h>

static void	relentless(t_minishell *mini)
{
	while (1)
	{
		fd_cleanup((mini));
		signal_base();
		(mini)->shell_status = 3;
		(mini)->line = readline(MY_MINI_NAME);
		line_add((mini));
		if ((!(mini)->line))
			general_free((mini), PROGRAM_FREE, 0, 0);
		else
		{
			if (general_check((mini)))
				continue ;
			lexer((mini));
			if (token_check((mini), 0))
				continue ;
			expander((mini));
			edit_list((mini));
			if (parser((mini)))
				continue ;
			executor((mini));
		}
		general_free((mini), LINE_FREE, 0, 0);
		add_history((mini)->line);
	}
}

int	main(int ac, char **av, char **env)
{
	t_minishell	**mini;

	mini = get_mini();
	(void)av;
	if (ac != 1)
	{
		ft_error(-1);
		exit(127);
	}
	(*mini) = s_malloc(NULL, 1, sizeof(t_minishell));
	env_list(env, (*mini));
	(*mini)->status = 0;
	signal(SIGINT, handler_sigint);
	relentless((*mini));
}
