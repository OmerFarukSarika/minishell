/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   edit_list.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agungor <agungor@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/13 13:35:07 by agungor           #+#    #+#             */
/*   Updated: 2024/08/25 21:45:19 by agungor          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include "../libft/libft.h"

void	node_join_free(t_token *cmd)
{
	char	*temp;
	t_token	*temp_node;

	temp = cmd->str;
	temp_node = cmd->next;
	cmd->str = my_strjoin(cmd->str, cmd->next->str);
	cmd->type = cmd->next->type;
	cmd->status = cmd->next->status;
	cmd->next = cmd->next->next;
	null_free((void *)&temp_node->str);
	null_free((void *)&temp);
	null_free((void *)&temp_node);
}

void	edit_list(t_minishell *mini)
{
	t_token	*cmd;

	cmd = mini->first_cmd;
	while (cmd && cmd->next)
	{
		if (cmd->type == WORD && (cmd->next->type == WORD
				|| cmd->next->type == SPACE_WORD) && (cmd->status != NO_QUOTE
				|| cmd->next->status != NO_QUOTE))
		{
			node_join_free(cmd);
			cmd = mini->first_cmd;
			continue ;
		}
		cmd = cmd->next;
	}
}
