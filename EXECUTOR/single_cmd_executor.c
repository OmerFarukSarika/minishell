/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   single_cmd_executor.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osarikay <osarikay@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/15 22:49:28 by agungor           #+#    #+#             */
/*   Updated: 2024/08/25 18:23:32 by osarikay         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include <sys/wait.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void	handle_exit_status(int *exit_status)
{
	int	status;
	int	result;

	if (WIFEXITED(*exit_status))
	{
		status = WEXITSTATUS(*exit_status);
		if (1 <= *exit_status && *exit_status <= 27)
			result = 128 + status;
		else
			result = status;
	}
	else
		result = 128 + *exit_status;
	*exit_status = result;
}

void	all_proccess_wait(t_cmd *cmd)
{
	while (cmd)
	{
		if (cmd->status != CMD_NOT_FOUND)
		{
			waitpid(cmd->pid, &((*get_mini())->exit_status), 0);
			handle_exit_status(&((*get_mini())->exit_status));
		}
		else if (cmd->status == CMD_NOT_FOUND)
			(*get_mini())->exit_status = 127;
		cmd = cmd->next;
	}
	(*get_mini())->shell_status = 0;
}

void	single_close_fd(t_token *token)
{
	while (token)
	{
		if (token->type == EXISTS_FILE)
		{
			safe_close(token->fd[0]);
		}
		else if (token->type == CREAT_FILE || token->type == CREAT_APPEND_FILE)
		{
			safe_close(token->fd[1]);
		}
		else if (token->type == D_LESS)
		{
			safe_close(token->fd[0]);
			safe_close(token->fd[1]);
		}
		token = token->next;
	}
}

static void	cleanup_fds_for_single_cmd(t_token *token)
{
	while (token)
	{
		if (token->type == EXISTS_FILE)
		{
			safe_close(token->fd[0]);
		}
		else if (token->type == CREAT_FILE || token->type == CREAT_APPEND_FILE)
		{
			safe_close(token->fd[1]);
		}
		else if (token->type == D_LESS)
		{
			safe_close(token->fd[0]);
			safe_close(token->fd[1]);
		}
		token = token->next;
	}
}

void	manage_fork_single_cmd(t_minishell *mini)
{
	t_cmd	*cmd;

	cmd = mini->first_command;
	if (cmd->status != CMD_NOT_FOUND)
	{
		(*get_mini())->shell_status = 2;
		signal_base();
		cmd->pid = fork();
		if (cmd->pid < 0)
		{
			perror("fork");
			general_free(mini, PROGRAM_FREE, -12, 1);
		}
		else if (cmd->pid == 0)
		{
			execve_with_childe(mini, cmd);
			exit(mini->exit_status);
		}
		else
			cleanup_fds_for_single_cmd(mini->first_cmd);
	}
}
