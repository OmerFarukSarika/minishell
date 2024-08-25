/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   special_parameters.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agungor <agungor@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/15 20:02:32 by osarikay          #+#    #+#             */
/*   Updated: 2024/08/25 21:46:06 by agungor          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include "../libft/libft.h"
#include <stdlib.h>

static void	questin_expander(t_minishell *mini)
{
	char	*temp;
	char	*exit_str;

	mini->end++;
	mini->start = mini->end + 1;
	temp = mini->result;
	exit_str = ft_itoa(mini->exit_status);
	mini->result = my_strjoin(mini->result, exit_str);
	free(temp);
	free(exit_str);
}

void	tilde_expander(t_minishell *mini, t_token *cmd)
{
	char	*temp;
	t_env	*env;

	temp = cmd->str;
	env = mini->first_env;
	while (env)
	{
		if (!ft_strncmp(env->name, "HOME", 4))
		{
			cmd->str = my_strdup(env->value);
			null_free((void *)&temp);
			return ;
		}
		env = env->next;
	}
}

int	is_special(t_minishell *mini, t_token *cmd)
{
	char	c;

	c = cmd->str[mini->end + 1];
	if (c && (c == '!' || c == '@' || c == '#' || c == '*' || c == '$'
			|| ft_isdigit(c)))
	{
		mini->end++;
		mini->start = mini->end + 1;
		if (c == '$')
			mini->dolar_index++;
		return (1);
	}
	else if (c == '?')
	{
		questin_expander(mini);
		return (1);
	}
	else if (!c)
		merge_strings_with_result(mini, cmd, mini->end, mini->end + 1);
	return (0);
}
