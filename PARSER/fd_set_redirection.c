/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fd_set_redirection.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agungor <agungor@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/29 10:21:45 by agungor           #+#    #+#             */
/*   Updated: 2024/08/04 01:54:25 by agungor          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <fcntl.h>
#include "../minishell.h"


//cmd ifadesine en son aktarmamız gereken bir fd değeri vardır. bunu sağlamak için

static int	safe_open(t_token *cmd, int *temp_fd, t_token_type token)
{
	//! buradaki bit_flagler değişebilir.
	if (token == CREAT_FILE)
		cmd->fd[1] = open(cmd->str, O_CREAT | O_RDWR, 0644);
	else if (token == CREAT_APPEND_FILE)
		cmd->fd[1] = open(cmd->str, O_CREAT | O_APPEND | O_RDWR, 0644);
	else if (token == EXISTS_FILE)
		cmd->fd[0] = open(cmd->str, O_RDONLY, 0644);	
																				//! hata durumunun da tutulması beklenebilir... alt line	|	else if mi olmalı düşünülecektir.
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

static int handle_file_fd(t_token *token, int *fd_input, int *fd_output)
{
	int		status;

	status = 0;
	if (token->type == CREAT_FILE)
		status = safe_open(token, fd_output, CREAT_FILE);
	else if (token->type == CREAT_APPEND_FILE)
		status = safe_open(token, fd_output, CREAT_APPEND_FILE);
	else if (token->type == EXISTS_FILE)
		status = safe_open(token, fd_input, EXISTS_FILE);
	else if (token->type == D_LESS)												//* burada ayarlanmalı
	{
		creat_fd_pipe_function(&token);												//* STDOUT_FILENO tarafından alınan string fd[0] 'na yazılmalı (yani pipe'ın yazma ucuna) command inputana da fd[1] verilmelidir.
		*fd_input = token->fd[1];
	}
	return (status);	
}

//!bu fonksiyon pipelardan sonra çalışıp gerekli fd değişikliklerini yapmakla sorumludur.

int setup_redirection_fds(t_token *token, int fd_input, int fd_output)
{
	t_token	*temp;
	
	temp = NULL;
	while (token)
	{
		//!write(1, "setup_redirection_fds\n", 23);				debug için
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
