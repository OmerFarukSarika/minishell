/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agungor <agungor@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/25 11:53:14 by agungor           #+#    #+#             */
/*   Updated: 2024/08/25 16:14:53 by agungor          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static void	manage_node_cmd(t_minishell *mini, t_token *cmd)
{
	t_cmd	*new;

	new = s_malloc(mini, 1, sizeof(t_cmd));
	new->token = (cmd);
	if (!mini->first_command)
		mini->first_command = new;
	else
	{
		mini->last_command->next = new;
		new->prev = mini->last_command;
	}
	mini->last_command = new;
}

static void	manage_node_pipe(t_minishell *mini, t_token *pipe)
{
	t_pipe	*new;

	new = s_malloc(mini, 1, sizeof(t_pipe));
	new->token = (pipe);
	if (!mini->first_pipe)
		mini->first_pipe = new;
	else
	{
		mini->last_pipe->next = new;
		new->prev = mini->last_pipe;
	}
	mini->last_pipe = new;
}

static void	create_abstract_tree(t_minishell *mini)
{
	t_token	*token;

	token = mini->first_cmd;
	while (token)
	{
		if (token->type == CMD)
			manage_node_cmd(mini, token);
		else if (token->type == PIPE)
			manage_node_pipe(mini, token);
		token = token->next;
	}
}

static void	edit_type_redirection(t_minishell *mini, bool flag)
{
	t_token	*cmd;

	cmd = mini->first_cmd;
	while (cmd)
	{
		if (cmd->next && cmd->type == O_GREATER)
			cmd->next->type = CREAT_FILE;
		else if (cmd->next && cmd->type == D_GREATER)
			cmd->next->type = CREAT_APPEND_FILE;
		else if (cmd->next && cmd->type == O_LESS)
			cmd->next->type = EXISTS_FILE;
		else if (cmd->type == D_LESS && cmd->next)
			cmd->next->type = HEREDOC;
		else if (flag && (cmd->type == WORD || cmd->type == SPACE_WORD))
		{
			cmd->type = CMD;
			flag = false;
		}
		else if (cmd->type == WORD || cmd->type == SPACE_WORD)
			cmd->type = WORD;
		else if (cmd->type == PIPE)
			flag = true;
		cmd = cmd->next;
	}
}

int	parser(t_minishell *mini)
{
	edit_type_redirection(mini, true);
	create_abstract_tree(mini);
	analyze_pipe_cmds(mini);
	if (determine_fd_of_nodes(mini))
		return (general_free(mini, LINE_FREE, -9, 0), -1);
	return (0);
}
