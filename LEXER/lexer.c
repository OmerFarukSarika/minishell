/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agungor <agungor@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/05 22:35:03 by osarikay          #+#    #+#             */
/*   Updated: 2024/07/29 13:00:21 by agungor          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

t_token_type	set_token(int c, int d)
{
	if (c == '|')
		return (PIPE);
	else if (c == '<' && d == '<')
		return (D_LESS);
	else if (c == '<')
		return (O_LESS);
	else if (c == '>' && d == '>')
		return (D_GREATER);
	else if (c == '>')
		return (O_GREATER);
	return (SPACE_WORD);					//!	MY_SPACE yerine SPACE_WORD dedim... ---> ilerdeki bir kaos durumunda buraya bakabiliriz :)
}

static void	which_qoute_utils(t_minishell *mini, char qoute, bool type_flag)
{
	if (qoute == '\'' && type_flag)
		cmd_add(mini, O_QUOTE, WORD);
	else if (qoute == '\'' && !type_flag)
		cmd_add(mini, O_QUOTE, SPACE_WORD);
	else if (qoute == '\"' && type_flag)
		cmd_add(mini, D_QUOTE, WORD);
	else if (qoute == '\"' && !type_flag)
		cmd_add(mini, D_QUOTE, SPACE_WORD);
}

static void	which_qoute(t_minishell *mini)
{
	char	qoute;
	bool	type_flag;

	type_flag = true;
	qoute = mini->line[mini->end];
	if (mini->line[mini->end + 1] == qoute)
	{
		mini->end += 1;
		mini->start = mini->end + 1;
		return ;
	}
	else if (mini->line[mini->end + 1] != qoute)
	{
		while (mini->line[++mini->end] != qoute && mini->line[mini->end])
			;
		if (mini->line[mini->end + 1] == ' ')
			type_flag = false;
		mini->end--;
		mini->start++;
		which_qoute_utils(mini, qoute, type_flag);
		mini->start++;
		mini->end++;
	}
}

void	lexer(t_minishell *mini)
{
	while (mini->line && mini->line[++mini->end])
	{
		if (mini->line[mini->end] == '\'' || mini->line[mini->end] == '\"')
			which_qoute(mini);
		else if (mini->line[mini->end] == '<')
			process_redirect(mini, '<');
		else if (mini->line[mini->end] == '>')
			process_redirect(mini, '>');
		else if (mini->line[mini->end + 1] == ' '
			|| mini->line[mini->end] == ' ')
			process_space(mini);
		else if (mini->line[mini->end + 1] == '|'
			|| mini->line[mini->end] == '|')
			process_pipe(mini);
		else if (mini->line[mini->end + 1] == '\0')
			cmd_add(mini, NO_QUOTE, WORD);
		else if (mini->line[mini->end + 1] == '\'') //! bunları ayırdım ve NO_QUOTE durumunu değiştirdim. Hangi case için çalışırse quote durumunu değişmektedir.
			cmd_add(mini, O_QUOTE, WORD);
		else if (mini->line[mini->end + 1] == '\"')
			cmd_add(mini, D_QUOTE, WORD);
	}
}
