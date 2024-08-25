/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agungor <agungor@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/25 16:27:50 by agungor           #+#    #+#             */
/*   Updated: 2024/08/25 17:55:34 by agungor          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	syntax_check(t_minishell *mini, int i)
{
	int	error_num;

	error_num = 0;
	if (mini->line[i] == '<' && mini->line[i + 1] == '>')
		error_num = -8;
	else if (mini->line[i] == '>' && mini->line[i + 1] == '<')
		error_num = -8;
	else if (mini->line[i] == '<' && mini->line[i + 1] == '|')
		error_num = -5;
	else if (mini->line[i] == '|' && mini->line[i + 1] == '>')
		error_num = -5;
	else if (mini->line[i] == '>' && mini->line[i + 1] == '|')
		error_num = -8;
	else if (mini->line[i] == '|' && mini->line[i + 1] == '<')
		error_num = -5;
	return (error_num);
}
