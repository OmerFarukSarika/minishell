/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agungor <agungor@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/05 19:54:07 by osarikay          #+#    #+#             */
/*   Updated: 2024/07/02 17:50:17 by agungor          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// ! Eğerki kapanmamış bir tırnak varsa false döndürür
static int	which_token(int token, unsigned int limit)
{
	int	error_num;

	error_num = 0;
	if (token == '<' && limit == 3)
		error_num = -3; // ! bash: syntax error near unexpected token `<'
	else if (token == '<' && limit > 3)
		error_num = -4; // ! bash: syntax error near unexpected token `<<'
	else if (token == '|' && limit > 1)
		error_num = -5; // ! bash: syntax error near unexpected token `|'
	else if (token == '>' && limit == 3)
		error_num = -6; // ! bash: syntax error near unexpected token `>'
	else if (token == '>' && limit > 3)
		error_num = -7; // ! bash: syntax error near unexpected token `>>'
	return (error_num);
}

static void	check_repeat(t_minishell *mini)
{
	int				i;
	char			token;
	unsigned int	limit;

	i = -1;
	token = '\0';
	while (mini->line[++i])
	{
		limit = 0;
		if (mini->line[i] == '|' || mini->line[i] == '<'
			|| mini->line[i] == '>')
		{
			token = mini->line[i];
			while (mini->line[i] == token)
			{
				i++;
				limit++;
			}
			if (limit >= 2)
				general_exit(mini, which_token(token, limit));
		}
	}
}

static void	check_qoute(t_minishell *mini)
{
	int		i;
	char	qoute;
	bool	flag;

	flag = false;
	i = -1;
	while (mini->line[++i])
	{
		if ((mini->line[i] == '\"' || mini->line[i] == '\'') && flag == false)
		{
			qoute = mini->line[i];
			flag = true;
		}
		else if (mini->line[i] == qoute && flag == true)
			flag = false;
	}
	if (flag)
		general_exit(mini, -2);
}

void	general_check(t_minishell *mini)
{
	int i;

	i = -1;
	check_qoute(mini); //! return durumu kaldırıldı hata oluşursa program kendisi içersinden exit atıyor.
	check_repeat(mini);
	while(mini->line[++i])
	{
		if (mini->line[i] == '<' && mini->line[i + 1] == '>')
			general_exit(mini, -8);
		else if (mini->line[i] == '>' && mini->line[i + 1] == '<')
			general_exit(mini, -8);
	}
	mini->start = 0;
	mini->end = -1;
}