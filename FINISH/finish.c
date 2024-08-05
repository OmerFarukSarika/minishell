/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   finish.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agungor <agungor@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/01 15:32:09 by osarikay          #+#    #+#             */
/*   Updated: 2024/08/05 19:23:31 by agungor          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	null_free(void **alloced_name)
{
	if (alloced_name && *alloced_name)
		free(*alloced_name);
	alloced_name = NULL;
}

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

int	general_free(t_minishell *mini, t_mode free_type, int error_num)
{
	if (mini)
	{
		if (free_type == LINE_FREE)
		{
			if (mini->first_cmd)
				cmd_free(mini);
			if (mini->first_pipe)
				pipe_free(mini);
			if (mini->first_command)
				command_free(mini);
			/* if (mini->execve_str)
				execve_str_free(mini); */
			fd_cleanup(mini);
		}
		else if (free_type == PROGRAM_FREE)
		{
			write(1, "PONZI\n", 7);
			cmd_free(mini);
			line_free(mini);
			if (mini->first_env)
				env_free(mini->first_env);
			null_free((void **)&mini);
		}
	}
	return (ft_error(error_num));
}

void	loop_free(char **str)
{
	while (str && *str)
	{
		free(*str);
		str++;
	}
	null_free((void **)str);
}
