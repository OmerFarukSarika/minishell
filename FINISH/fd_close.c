/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fd_close.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agungor <agungor@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/29 17:31:34 by agungor           #+#    #+#             */
/*   Updated: 2024/07/31 16:37:18 by agungor          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static void	safe_close(int fd)
{
	if (fd != -1 && /* *fd != STDERR_FILENO && */ fd != STDIN_FILENO
		&& fd != STDOUT_FILENO)
	{

		close(fd);
	printf("{{{{%d}}}}\n", fd);
	}
}

void	fd_cleanup(t_minishell *mini)
{
	t_token *token;

	token = mini->first_cmd;
	while (token)
	{
		if (token->type == PIPE || token->type == D_LESS)		//! de les bilgisi nerede tutulursa oradan close at çünkü içerdeki tüm 
		{
			safe_close(token->fd[0]);
			safe_close(token->fd[1]);
		}
		else if (token->type == EXISTS_FILE)		//! file olmalı
			safe_close(token->fd[0]);
		else if (token->type == CREAT_FILE || token->type == CREAT_APPEND_FILE)
			safe_close(token->fd[1]);
		token = token->next;
	}
}