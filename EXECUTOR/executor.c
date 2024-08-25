/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agungor <agungor@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/01 12:50:10 by agungor           #+#    #+#             */
/*   Updated: 2024/08/25 14:01:39 by agungor          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	executor(t_minishell *mini)
{
	manage_heredoc_input(mini);
	if (mini->handle_heredoc)
	{
		mini->handle_heredoc = false;
		return ;
	}
	(*get_mini())->shell_status = 0;
	analyze_code_type(mini);
	prepare_executor(mini);
	management_executor(mini);
}
