/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osarikay <osarikay@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/01 12:50:10 by agungor           #+#    #+#             */
/*   Updated: 2024/08/06 13:11:11 by osarikay         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	executor(t_minishell *mini)
{
	manage_heredoc_input(mini);
	analyze_code_type(mini);
	prepare_executor(mini);
	builtin(mini);
}
