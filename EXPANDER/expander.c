/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agungor <agungor@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/05 15:13:02 by agungor           #+#    #+#             */
/*   Updated: 2024/08/01 19:46:59 by agungor          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../libft/libft.h"
#include "../minishell.h"

static void tilde_expander(t_minishell *mini, t_token *cmd)
{
	char	*temp;
	t_env	*env;

	temp = cmd->str;
	env  = mini->first_env;
	while (env)
	{
		if (!ft_strncmp(env->name, "HOME", 4))
		{
			cmd->str = ft_strdup(env->value);
			null_free((void *)&temp);
			return ;
		}
		env =  env->next;
	}
}

static void	dolar_array_creating(t_minishell *mini, t_token *cmd)
{
	int	i;
	int	j;
	int	size;

	i = -1;
	size = 0;
	while (cmd->str[++i])
		if (cmd->str[i] == '$')
			size++;
	mini->dolar_array = s_malloc(mini, size + 1, sizeof(int));
	i = -1;
	j = -1;
	while (cmd->str[++i])
		if (cmd->str[i] == '$')
			mini->dolar_array[++j] = i;
	mini->dolar_array[++j] = i;
}

int	dolar_check(t_token *cmd)
{
	int	i;

	i = -1;
	while (cmd->str[++i])
		if (cmd->str[i] == '$')
			return (1);
	return (0);
}

char	*start_end_cpy(t_minishell *mini, char *cmd_str, int start, int end)
{
	int		i;
	char	*result;

	i = 0;
	result = s_malloc(mini, 1, end - start + 2);
	while (start <= end)
		result[i++] = cmd_str[start++];
	result[i] = '\0';
	return (result);
}

void	expander(t_minishell *mini)
{
	t_token	*cmd;

	cmd = mini->first_cmd;
	while (cmd)
	{
		//!special_parameters(mini);
		mini->length = 0;
		if (cmd->prev && cmd->prev->type != D_LESS)
		{
			if (cmd->status != O_QUOTE && dolar_check(cmd))
			{
				// expand_dollar_with_question(mini, cmd);
				dolar_array_creating(mini, cmd);
				mini->dolar_index = 0;
				mini->result = ft_strdup("");
				expander_center(mini, cmd);
				cmd->str = ft_strdup(mini->result);
				null_free((void *)&mini->result);
				null_free((void *)&mini->dolar_array);
			}
			else if (cmd->status == NO_QUOTE && cmd->str[0] == '~' && !cmd->str[1])
				tilde_expander(mini, cmd);
		}
		cmd = cmd->next;
	}
}
