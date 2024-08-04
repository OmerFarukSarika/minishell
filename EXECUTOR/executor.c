/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agungor <agungor@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/01 12:50:10 by agungor           #+#    #+#             */
/*   Updated: 2024/08/04 13:05:50 by agungor          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	executor(t_minishell *mini)
{
	manage_heredoc_input(mini);
	analyze_code_type(mini);
	prepare_executor(mini);
	
	
}
