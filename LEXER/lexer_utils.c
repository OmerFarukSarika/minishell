/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agungor < agungor@student.42kocaeli.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/14 11:29:51 by osarikay          #+#    #+#             */
/*   Updated: 2024/07/27 01:03:52 by agungor          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	process_space(t_minishell *mini)
{
	if (mini->line[mini->end] != ' ')
	{
		cmd_add(mini, NO_QUOTE, set_token(mini->line[mini->end], \
		mini->line[mini->end + 1]));
	}
	while (mini->line[mini->end] == ' ' && mini->line[mini->end + 1] == ' ')
		mini->end++;
	mini->start = mini->end + 1;
}

void	process_redirect(t_minishell *mini, char redirect)
{
	bool	flag;

	flag = false;
	mini->end--;
	if (mini->end > mini->start)
		cmd_add(mini, NO_QUOTE, WORD);
	mini->end++;
	if (mini->line[mini->end + 1] == redirect)
	{
		mini->end++;
		flag = true;
	}
	if (!flag && redirect == '<')
		cmd_add(mini, NO_QUOTE, O_LESS);
	else if (!flag && redirect == '>')
		cmd_add(mini, NO_QUOTE, O_GREATER);
	else if (flag && redirect == '<')
		cmd_add(mini, NO_QUOTE, D_LESS);
	else if (flag && redirect == '>')
		cmd_add(mini, NO_QUOTE, D_GREATER);
}

void	process_pipe(t_minishell *mini)
{
	if (mini->line[mini->end] == '|')
		cmd_add(mini, NO_QUOTE, PIPE);
	else
		cmd_add(mini, NO_QUOTE, WORD);
}
