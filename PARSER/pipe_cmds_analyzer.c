/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipe_cmds_analyzer.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osarikay <osarikay@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/13 15:35:05 by agungor           #+#    #+#             */
/*   Updated: 2024/08/25 18:19:25 by osarikay         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include <stdlib.h>

static void	analyze_pipe_cmds_utils(t_minishell *mini, t_token *token)
{
	t_pipe	*pipe;

	pipe = mini->first_pipe;
	while (pipe)
	{
		token = pipe->token;
		token = token->next;
		while (token && token->type != PIPE)
		{
			if (token->type == CMD)
			{
				pipe->right_cmd_exists = true;
				if (pipe->next)
					pipe->next->left_cmd_exists = true;
				break ;
			}
			token = token->next;
		}
		pipe = pipe->next;
	}
}

void	analyze_pipe_cmds(t_minishell *mini)
{
	t_token	*token;

	if (mini->first_pipe)
		token = mini->first_pipe->token;
	else
		token = NULL;
	while (token)
	{
		if (token->type == CMD)
		{
			mini->first_pipe->left_cmd_exists = true;
			break ;
		}
		token = token->prev;
	}
	analyze_pipe_cmds_utils(mini, token);
}
