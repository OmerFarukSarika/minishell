/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agungor <agungor@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/05 22:35:03 by osarikay          #+#    #+#             */
/*   Updated: 2024/07/02 18:50:25 by agungor          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static void	which_qoute(t_minishell *mini)
{
	char	qoute;

	qoute = mini->line[mini->end];
	//! ""omer"" ifadesinin içimdeki "" ların boşluk şeklinde link liste eklenmemesi için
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
		mini->end--;
		mini->start++;
		if (qoute == '\'')
			cmd_add(mini, O_QUOTE, CMD);
		else if (qoute == '\"')
			cmd_add(mini, D_QUOTE, CMD);
		mini->end++;
		mini->start++;
	}
}

static void	process_space(t_minishell *mini)
{
	while (mini->line[mini->end] == ' ' && mini->line[mini->end + 1] == ' ')
		mini->end++;
	if (mini->line[mini->end + 1] == ' ')
		cmd_add(mini, NO_QUOTE, CMD);
	else if (mini->line[mini->end] == ' ')
		cmd_add(mini, NO_QUOTE, SPACE);
}

static void	process_redirect(t_minishell *mini, char redirect)
{
	bool	flag;

	flag = false;
	mini->end--;
	if (mini->end >= mini->start)
	{
		cmd_add(mini, NO_QUOTE, CMD);
		write(1, "D\n", 2);
	} 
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

static void	process_pipe(t_minishell *mini)
{
	if (mini->line[mini->end] == '|')
		cmd_add(mini, NO_QUOTE, PIPE);
	else
		cmd_add(mini, NO_QUOTE, CMD);
}

void	lexer(t_minishell *mini)
{
	while (mini->line[++mini->end])
	{
		if (mini->line[mini->end] == '\'' || mini->line[mini->end] == '\"')
		{
			write(1, "a\n", 2);
			which_qoute(mini);
		}
		else if ((mini->line[mini->end + 1] == ' '
				|| mini->line[mini->end] == ' '))
			process_space(mini);
		else if (mini->line[mini->end + 1] == '|'
			|| mini->line[mini->end] == '|')
			process_pipe(mini);
		else if (mini->line[mini->end] == '<')
		{
			process_redirect(mini, '<');
		}
		else if (mini->line[mini->end] == '>')
			process_redirect(mini, '>');
		else if (mini->line[mini->end + 1] == '\0')
		{
			write(1, "E\n", 2);
			cmd_add(mini, NO_QUOTE, MY_NULL);
		}
		else if (mini->line[mini->end + 1] == '\''
			|| mini->line[mini->end + 1] == '\"')
		{
			write(1, "b\n", 2);
			cmd_add(mini, MY_SPACE, CMD);
		}
	}
	//!normalize_quotes(mini);
}
//* ->> ""arif"" girdisinde arif ifadesinin yutulmaması için
//! parçalamanın caseleri burada bulunacak ve içerisine de buradaki (cmd_add) fonksiyonuna göre çalışacak