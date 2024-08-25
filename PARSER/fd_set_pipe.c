/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fd_set_pipe.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osarikay <osarikay@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/27 17:07:26 by agungor           #+#    #+#             */
/*   Updated: 2024/08/25 18:20:11 by osarikay         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include <unistd.h>
#include <stdio.h>

void	creat_fd_pipe_function(t_token **cmd)
{
	if (pipe((*cmd)->fd) == -1)
		perror("pipe");
}

static void	setup_pipe_node_fds(t_minishell *mini)
{
	t_cmd	*cmd;
	t_pipe	*pipe;

	pipe = mini->first_pipe;
	if (mini->first_command)
		cmd = mini->first_command;
	else
		return ;
	while (pipe && pipe->token)
	{
		creat_fd_pipe_function(&(pipe->token));
		if (pipe->left_cmd_exists)
		{
			if (cmd && cmd->token)
				cmd->token->fd[1] = pipe->token->fd[1];
			cmd = cmd->next;
		}
		if (pipe->right_cmd_exists)
		{
			if (cmd && cmd->token)
				cmd->token->fd[0] = pipe->token->fd[0];
		}
		pipe = pipe->next;
	}
}

static void	set_default_node_fds(t_token *node)
{
	while (node)
	{
		node->fd[0] = STDIN_FILENO;
		node->fd[1] = STDOUT_FILENO;
		node = node->next;
	}
}

int	determine_fd_of_nodes(t_minishell *mini)
{
	set_default_node_fds(mini->first_cmd);
	setup_pipe_node_fds(mini);
	if (setup_redirection_fds(mini->first_cmd, 0, 1))
		return (-1);
	return (0);
}
