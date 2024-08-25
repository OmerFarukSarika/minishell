/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fd_set_redirection.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agungor <agungor@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/29 10:21:45 by agungor           #+#    #+#             */
/*   Updated: 2024/08/25 22:36:24 by agungor          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include <fcntl.h>
#include <stdio.h>

static int	safe_open(t_token *cmd, int *temp_fd, t_token_type token)
{
	if (token == CREAT_FILE)
		cmd->fd[1] = open(cmd->str, O_CREAT | O_RDWR, 0644);
	else if (token == CREAT_APPEND_FILE)
		cmd->fd[1] = open(cmd->str, O_CREAT | O_APPEND | O_RDWR, 0644);
	else if (token == EXISTS_FILE)
		cmd->fd[0] = open(cmd->str, O_RDONLY, 0644);
	if (token == CREAT_FILE || token == CREAT_APPEND_FILE)
		*temp_fd = cmd->fd[1];
	else if (token == EXISTS_FILE)
		*temp_fd = cmd->fd[0];
	if (cmd->fd[1] == -1 || cmd->fd[0] == -1)
	{
		perror("open");
		return (-1);
	}
	return (0);
}

static int	handle_file_fd(t_token *token, int *fd_input, int *fd_output)
{
	int	status;

	status = 0;
	if (token->type == CREAT_FILE)
		status = safe_open(token, fd_output, CREAT_FILE);
	else if (token->type == CREAT_APPEND_FILE)
		status = safe_open(token, fd_output, CREAT_APPEND_FILE);
	else if (token->type == EXISTS_FILE)
		status = safe_open(token, fd_input, EXISTS_FILE);
	else if (token->type == D_LESS)
	{
		creat_fd_pipe_function(&token);
		*fd_input = token->fd[0];
	}
	return (status);
}

int	setup_redirection_fds(t_token *token, int fd_input, int fd_output)
{
	t_token	*temp;

	temp = NULL;
	while (token)
	{
		fd_input = 0;
		fd_output = 1;
		while (token && token->type != PIPE)
		{
			if (token->type == CMD)
				temp = token;
			if (handle_file_fd(token, &fd_input, &fd_output))
				return (-1);
			token = token->next;
		}
		if (temp && fd_input != 0)
			temp->fd[0] = fd_input;
		if (temp && fd_output != 1)
			temp->fd[1] = fd_output;
		if (token && token->type == PIPE)
			token = token->next;
	}
	return (0);
}
