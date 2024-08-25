/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fd_close.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osarikay <osarikay@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/29 17:31:34 by agungor           #+#    #+#             */
/*   Updated: 2024/08/25 18:18:27 by osarikay         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include <unistd.h>

void	safe_close(int fd)
{
	if (fd != -1 && fd != STDERR_FILENO && fd != STDIN_FILENO
		&& fd != STDOUT_FILENO)
		close(fd);
}

void	fd_cleanup(t_minishell *mini)
{
	t_token	*token;

	token = mini->first_cmd;
	while (token)
	{
		if (token->type == PIPE || token->type == D_LESS)
		{
			safe_close(token->fd[0]);
			safe_close(token->fd[1]);
		}
		else if (token->type == EXISTS_FILE)
			safe_close(token->fd[0]);
		else if (token->type == CREAT_FILE || token->type == CREAT_APPEND_FILE)
			safe_close(token->fd[1]);
		token = token->next;
	}
}

void	cleanup_fds_between_pipes(t_pipe *pipe)
{
	t_token	*token;

	token = pipe->token;
	if (token && token->type == PIPE)
	{
		safe_close(token->fd[0]);
		safe_close(token->fd[1]);
		token = token->next;
	}
	while (token && token->type != PIPE)
	{
		if (token->type == EXISTS_FILE)
			safe_close(token->fd[0]);
		else if (token->type == CREAT_FILE || token->type == CREAT_APPEND_FILE)
			safe_close(token->fd[1]);
		else if (token->type == D_LESS)
		{
			safe_close(token->fd[0]);
			safe_close(token->fd[1]);
		}
		token = token->next;
	}
}

void	cleanup_fds_just_pipe_left(t_pipe *pipe)
{
	t_token	*token;

	token = pipe->token;
	while (token)
	{
		if (token->type == EXISTS_FILE)
			safe_close(token->fd[0]);
		else if (token->type == CREAT_FILE || token->type == CREAT_APPEND_FILE)
			safe_close(token->fd[1]);
		else if (pipe->token->type == D_LESS)
		{
			safe_close(token->fd[0]);
			safe_close(token->fd[1]);
		}
		token = token->prev;
	}
}
