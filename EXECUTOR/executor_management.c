/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor_management.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osarikay <osarikay@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/10 03:36:41 by agungor           #+#    #+#             */
/*   Updated: 2024/08/25 18:22:37 by osarikay         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>

void	execve_with_childe(t_minishell *mini, t_cmd *cmd)
{
	if (cmd->token->fd[1] != STDOUT_FILENO)
		dup2(cmd->token->fd[1], STDOUT_FILENO);
	if (cmd->token->fd[0] != STDIN_FILENO)
		dup2(cmd->token->fd[0], STDIN_FILENO);
	if (cmd->token->type == BUILTIN)
	{
		single_exec_builtin(mini, cmd->token);
		exit(EXIT_SUCCESS);
	}
	else if (cmd->token->type == CMD)
	{
		fd_cleanup(mini);
		if (execve(cmd->path, cmd->str, mini->env) == -1)
			general_free(mini, PROGRAM_FREE, -13, 1);
		else
			exit(0);
	}
}

static void	fork_creat_for_cmd(t_minishell *mini, t_cmd *cmd,
		void (*close_fd)(t_pipe *), t_pipe *pipe)
{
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
			exit(EXIT_FAILURE);
		}
		else
		{
			close_fd(pipe);
		}
	}
}

static void	manage_fork_multi_cmd(t_minishell *mini)
{
	t_cmd	*cmd;
	t_pipe	*pipe;

	pipe = mini->first_pipe;
	cmd = mini->first_command;
	while (pipe)
	{
		if (!pipe->prev)
		{
			if (pipe->left_cmd_exists)
			{
				fork_creat_for_cmd(mini, cmd, cleanup_fds_just_pipe_left, pipe);
				cmd = cmd->next;
			}
		}
		if (pipe->right_cmd_exists)
		{
			fork_creat_for_cmd(mini, cmd, cleanup_fds_between_pipes, pipe);
			cmd = cmd->next;
		}
		cleanup_fds_just_pipe_left(pipe);
		cleanup_fds_between_pipes(pipe);
		pipe = pipe->next;
	}
}

void	management_executor(t_minishell *mini)
{
	if (mini->first_pipe)
	{
		manage_fork_multi_cmd(mini);
	}
	else if (mini->cmd_count == 1)
	{
		manage_fork_single_cmd(mini);
	}
	else if (mini->builtin_count == 1)
	{
		single_exec_builtin(mini, mini->first_command->token);
	}
	all_proccess_wait(mini->first_command);
}
