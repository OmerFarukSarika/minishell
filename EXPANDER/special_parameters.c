/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   special_parameters.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agungor <agungor@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/15 20:02:32 by osarikay          #+#    #+#             */
/*   Updated: 2024/07/29 13:00:37 by agungor          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	is_special(t_minishell *mini, t_token *cmd)
{
	char	c;

	//!c = '\0';
	c = cmd->str[mini->end + 1];	
	if (c && (c == '!' || c == '@' || c == '#' || c == '*' || c == '$' || ft_isdigit(c)))
	{
		mini->end++;
		mini->start = mini->end + 1;
		if (c == '$')
			mini->dolar_index++;
		return (1);
	}
	else if (c == '?')
	{
		merge_strings_with_result(mini, cmd, mini->end, mini->end + 1);
		mini->end++;
		mini->start = mini->end + 1;
		return (1);
	}
	else if (!c)
		merge_strings_with_result(mini, cmd, mini->end, mini->end + 1);
	return (0);
}
