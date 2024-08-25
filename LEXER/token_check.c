/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_check.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osarikay <osarikay@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/23 15:51:27 by agungor           #+#    #+#             */
/*   Updated: 2024/08/25 18:18:54 by osarikay         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include <stdlib.h>

int	token_check(t_minishell *mini, int error_num)
{
	t_token	*token;

	token = NULL;
	if (mini->first_cmd)
		token = mini->first_cmd;
	if (token && !token->next && !token->prev && token->type)
	{
		if (token->type == O_LESS)
			error_num = -3;
		else if (token->type == D_LESS)
			error_num = -4;
		else if (token->type == PIPE)
			error_num = -5;
		else if (token->type == O_GREATER)
			error_num = -6;
		else if (token->type == D_GREATER)
			error_num = -7;
		general_free(mini, LINE_FREE, error_num, 0);
		if (error_num)
		{
			mini->exit_status = 258;
			return (-1);
		}
	}
	return (0);
}
