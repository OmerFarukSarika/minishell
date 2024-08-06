/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osarikay <osarikay@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/05 19:54:07 by osarikay          #+#    #+#             */
/*   Updated: 2024/08/06 15:23:52 by osarikay         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	jump_qoute(t_minishell *mini, int i)
{
	char	token;

	token = mini->line[i];
	i++;
	while (mini->line[i + 1] && /* mini->line && */ mini->line[i] != token)
		i++;
	return (i);
}

static int	which_token(int token, unsigned int limit)
{
	int	error_num;

	error_num = 0;
	if (token == '<' && limit == 3)
		error_num = -3;
	else if (token == '<' && limit > 3)
		error_num = -4;
	else if (token == '|' && limit > 1)
		error_num = -5;
	else if (token == '>' && limit == 3)
		error_num = -6;
	else if (token == '>' && limit > 3)
		error_num = -7;
	return (error_num);
}

static int	check_repeat(t_minishell *mini)
{
	int				i;
	char			token;
	int				limit;

	i = 0;
	while (mini->line[i])
	{
		if ((mini->line[i] == '\"' || mini->line[i] == '\'') && is_token(mini->line, i + 1))
		{
			i = jump_qoute(mini, i);
		}
		limit = 0;
		if (is_token(mini->line, i))
		{
			token = mini->line[i];
			while (mini->line[i] && mini->line[i++] == token)
				limit++;
			if (limit >= 2)
				return (general_free(mini, LINE_FREE, which_token(token,
							limit)));
		}
		else
			i++;
	}
	return (0);
}

static int	check_qoute(t_minishell *mini)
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
		else if (flag == true && mini->line[i] == qoute)
			flag = false;
	}
	if (flag)
		return (general_free(mini, LINE_FREE, -2));
	return (0);
}

int	general_check(t_minishell *mini)
{
	int	i;

	mini->start = 0;
	mini->end = -1;
	i = -1;
	if (check_qoute(mini))
		return (-2);
	else if (check_repeat(mini))
		return (-3);
	while (mini->line[++i])
	{
		if (mini->line[i] == '\"' || mini->line[i] == '\'')
		{
			i = jump_qoute(mini, i);
			//rintf("ASK İLE HUŞU İLE\n");
		}
		if (mini->line[i] == '<' && mini->line[i + 1] == '>')
			return (general_free(mini, LINE_FREE, -8));
		else if (mini->line[i] == '>' && mini->line[i + 1] == '<')
			return (general_free(mini, LINE_FREE, -8));
		else if (mini->line[i] == '<' && mini->line[i + 1] == '|')
			return (general_free(mini, LINE_FREE, -5));
	}
	return (0);
}
