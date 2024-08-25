/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agungor <agungor@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/13 19:13:17 by osarikay          #+#    #+#             */
/*   Updated: 2024/08/25 22:37:07 by agungor          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include "../libft/libft.h"
#include <stdlib.h>

int	valid_input_unset(char *cmd)
{
	int	i;

	i = 0;
	if (cmd[0] == '_' && cmd[1] == '\0')
		return (0);
	if ((ft_isalpha(cmd[i]) == 0) && cmd[i] != '_')
	{
		ft_putstr_fd("minishell: unset: `", 2);
		ft_putstr_fd(cmd, 2);
		ft_putendl_fd("`: not a valid identifier", 2);
		return (1);
	}
	i++;
	while (cmd[i])
	{
		if ((ft_isascii(cmd[i]) == 0) && cmd[i] != '_' && cmd[i] != '=')
		{
			ft_putstr_fd("minishell: unset: `", 2);
			ft_putstr_fd(cmd, 2);
			ft_putendl_fd("`: not a valid identifier", 2);
			return (1);
		}
		i++;
	}
	return (0);
}

void	env_remove(t_minishell *mini, char *name)
{
	t_env	*env;
	t_env	*prev;

	env = mini->first_env;
	prev = env;
	while (env)
	{
		if (ft_strlen(env->name) == ft_strlen(name) && ft_strncmp(env->name,
				name, ft_strlen(env->name)) == 0)
		{
			prev->next = env->next;
			free(env->name);
			free(env->value);
			free(env);
			mini->last_env = prev;
			return ;
		}
		prev = env;
		env = env->next;
	}
}

int	ft_unset(t_minishell *mini, t_token *token)
{
	int	i;

	i = 1;
	if (token->next)
		token = token->next;
	while (token)
	{
		if (!valid_input_unset(token->str))
		{
			if (is_there_env(mini, token->str))
				env_remove(mini, token->str);
		}
		token = token->next;
	}
	return (0);
}
