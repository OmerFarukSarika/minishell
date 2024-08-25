/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agungor <agungor@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/14 11:35:50 by osarikay          #+#    #+#             */
/*   Updated: 2024/08/25 21:45:57 by agungor          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../libft/libft.h"
#include "../minishell.h"

void	merge_strings_with_result(t_minishell *mini, t_token *cmd, int start,
		int end)
{
	mini->temp_str = mini->result;
	mini->selected_str = start_end_cpy(mini, cmd->str, start, end);
	mini->result = my_strjoin(mini->result, mini->selected_str);
	null_free((void *)&mini->selected_str);
	null_free((void *)&mini->temp_str);
}

static void	expand_matching_env_variable(t_minishell *mini, t_env *env)
{
	char	*temp_str;

	temp_str = mini->result;
	if (env->value)
	{
		mini->result = my_strjoin(mini->result, env->value);
		null_free((void *)&temp_str);
	}
}

int	len_cmd(char *cmd)
{
	int	len;

	len = 0;
	while (cmd[len] && (ft_isalnum(cmd[len]) || cmd[len] == '_'))
		len++;
	return (len);
}

void	find_env_variables(t_minishell *mini, t_token *cmd)
{
	int		cmd_len;
	t_env	*env;

	cmd_len = len_cmd(&cmd->str[mini->start]);
	env = mini->first_env;
	while (env)
	{
		mini->env_name_len = ft_strlen(env->name);
		if (mini->env_name_len == cmd_len && !ft_strncmp(env->name,
				&cmd->str[mini->start], mini->env_name_len))
		{
			expand_matching_env_variable(mini, env);
			break ;
		}
		env = env->next;
	}
	mini->end += cmd_len;
	mini->start = mini->end + 1;
}

void	expander_center(t_minishell *mini, t_token *cmd)
{
	mini->start = 0;
	mini->end = -1;
	while (cmd->str[++mini->end])
	{
		if (cmd->str[mini->end] == '$')
		{
			mini->dolar_index++;
			if (is_special(mini, cmd))
			{
				continue ;
			}
			mini->start = mini->end + 1;
			find_env_variables(mini, cmd);
		}
		else
		{
			mini->end = mini->dolar_array[mini->dolar_index] - 1;
			merge_strings_with_result(mini, cmd, mini->start,
				mini->dolar_array[mini->dolar_index] - 1);
			mini->start = mini->end + 1;
		}
	}
	null_free((void **)&(cmd->str));
}
