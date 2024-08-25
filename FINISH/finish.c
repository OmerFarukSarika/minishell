/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   finish.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agungor <agungor@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/01 15:32:09 by osarikay          #+#    #+#             */
/*   Updated: 2024/08/25 22:34:44 by agungor          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include <stdio.h>
#include <stdlib.h>

void	cmd_free(t_minishell *mini)
{
	t_token	*temp;

	while (mini->first_cmd)
	{
		temp = mini->first_cmd;
		mini->first_cmd = mini->first_cmd->next;
		null_free((void *)&(temp->str));
		null_free((void *)&(temp));
	}
}

void	line_free(t_minishell *mini)
{
	t_line	*temp;

	while (mini->first_line)
	{
		temp = mini->first_line;
		mini->first_line = mini->first_line->next;
		null_free((void **)&(temp->line));
		null_free((void **)&(temp));
	}
}

static void	general_free_utils(t_minishell *mini, int exit_status)
{
	cmd_free(mini);
	line_free(mini);
	if (mini->first_env)
		env_free(mini->first_env);
	null_free((void **)&mini);
	exit(exit_status);
}

int	general_free(t_minishell *mini, t_mode free_type, int error_num,
		int exit_status)
{
	if (mini)
	{
		if (free_type == LINE_FREE)
		{
			fd_cleanup(mini);
			if (mini->path_str)
				path_free(mini);
			execve_cmd_str_free(mini);
			if (mini->first_pipe)
				pipe_free(mini);
			if (mini->first_cmd)
				cmd_free(mini);
			if (mini->first_command)
				command_free(mini);
			if (mini->env)
				loop_free(mini->env);
		}
		else if (free_type == PROGRAM_FREE)
		{
			if ((!(mini)->line))
				printf("exit\n");
			general_free_utils(mini, exit_status);
		}
	}
	return (ft_error(error_num));
}

void	loop_free(char **str)
{
	char	**temp;

	temp = str;
	while (str && *str)
	{
		null_free((void *)&(*str));
		str++;
	}
	free(temp);
	(*get_mini())->env = NULL;
}
