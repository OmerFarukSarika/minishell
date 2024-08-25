/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   finish2.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osarikay <osarikay@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/30 14:01:36 by agungor           #+#    #+#             */
/*   Updated: 2024/08/25 18:18:00 by osarikay         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include <stdlib.h>

void	null_free(void **alloced_name)
{
	if (alloced_name && *alloced_name)
		free(*alloced_name);
	*alloced_name = NULL;
}

void	pipe_free(t_minishell *mini)
{
	t_pipe	*temp;

	while (mini->first_pipe)
	{
		temp = mini->first_pipe;
		mini->first_pipe = mini->first_pipe->next;
		null_free((void *)&temp);
	}
}

void	command_free(t_minishell *mini)
{
	t_cmd	*temp;

	while (mini->first_command)
	{
		temp = mini->first_command;
		mini->first_command = mini->first_command->next;
		null_free((void *)&temp);
	}
}

void	path_free(t_minishell *mini)
{
	int	i;

	i = -1;
	while (mini->path_str[++i])
		null_free((void *)&mini->path_str[i]);
	null_free((void *)&mini->path_str);
}

void	execve_cmd_str_free(t_minishell *mini)
{
	t_cmd	*cmd;
	char	**temp;

	cmd = mini->first_command;
	while (cmd)
	{
		temp = cmd->str;
		if (cmd->token->type == CMD && cmd->str)
			null_free((void *)&cmd->str);
		if (cmd->token->type == CMD && cmd->path)
			null_free((void *)&cmd->path);
		null_free((void **)&cmd->str);
		cmd = cmd->next;
	}
}
