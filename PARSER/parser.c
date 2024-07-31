/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agungor <agungor@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/25 11:53:14 by agungor           #+#    #+#             */
/*   Updated: 2024/07/31 19:12:03 by agungor          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

//!	echo ali | > OMER5 < arif cat << esat < hasan3 | cat --> önce heredoc
//* execve ye gidecek komutun ne olduğu ?
//* o komutun hangi fd üzerinden çalışacağını ?

static void manage_node_cmd(t_minishell *mini, t_token *cmd)
{
	t_cmd	*new;

	new = s_malloc(mini, 1, sizeof(t_cmd));
	new->token = (cmd);					//* buda command bilgisini doldurduğumuz yerdir.
	if (!mini->first_command)
		mini->first_command = new;
	else
	{
		mini->last_command->next = new;
		new->prev = mini->last_command;
	}
	mini->last_command = new;
}

static void manage_node_pipe(t_minishell *mini, t_token *pipe)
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
	/* t_pipe	*pipe = mini->first_pipe;
	while (pipe)
	{
		printf("token_str = %s\n", pipe->token->str);
		pipe = pipe->next;
	}
	exit(0); */
}

static void	edit_type_redirection(t_minishell *mini)
{
	bool	flag;
	t_token	*cmd;

	flag = true;
	cmd = mini->first_cmd;
	while(cmd)
	{
		if (cmd->type == O_GREATER)
			cmd->next->type = CREAT_FILE;
		else if(cmd->type == D_GREATER)
			cmd->next->type = CREAT_APPEND_FILE;
		else if (cmd->type == O_LESS)
			cmd->next->type = EXISTS_FILE;
		else if (flag && (cmd->type == WORD || cmd->type == SPACE_WORD))
		{
			cmd->type = CMD;
			flag = false;
		}			
		else if (cmd->type == WORD || cmd->type == SPACE_WORD)
			cmd->type = WORD;
		else if (cmd->type == PIPE)							//! her pipe durumunda tekrardan cmd ihtimalini göze alarak çalıştırıyorum.
			flag = true;
		cmd = cmd->next;
	}
}


//! << > bu ifadede alınan sonuç -----> Segmentation fault: 11 :/

int	parser(t_minishell *mini)
{
	edit_type_redirection(mini);
	create_abstract_tree(mini);
	//! pipe içerisindeki çalışması düşünülen fonksiyon	
	if (determine_fd_of_nodes(mini))
		return (general_free(mini, LINE_FREE, -9), -1);
	return (0);
}
