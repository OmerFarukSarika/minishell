/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agungor <agungor@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/24 21:26:28 by agungor           #+#    #+#             */
/*   Updated: 2024/08/25 22:38:05 by agungor          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../libft/libft.h"
#include "../minishell.h"
#include <stdlib.h>

void	free_split(char **split)
{
	int	i;

	if (!split)
		return ;
	i = 0;
	while (split[i])
	{
		free(split[i]);
		i++;
	}
	free(split);
}

int	is_any_equal(char *name)
{
	int	i;

	i = 0;
	while (name[i])
	{
		if (name[i] == '=' && i)
			return (i);
		i++;
	}
	return (0);
}

int	env_change(t_minishell *mini, char *name)
{
	t_env	*env;
	char	**temp;

	env = mini->first_env;
	temp = ft_split(name, '=');
	if (temp)
	{
		while (env)
		{
			if (temp && ft_strlen(env->name) == ft_strlen(temp[0])
				&& ft_strncmp(env->name, temp[0], ft_strlen(env->name)) == 0
				&& is_any_equal(name))
			{
				null_free((void *)&env->value);
				if (temp[1] == NULL && is_any_equal(name))
					env->value = my_strdup("");
				else if (temp[1] != NULL)
					env->value = temp[1];
				return (free(temp[0]), free(temp), 1);
			}
			env = env->next;
		}
		free_split(temp);
	}
	return (0);
}

int	is_there_env(t_minishell *mini, char *name)
{
	t_env	*env;

	env = mini->first_env;
	while (env)
	{
		if (ft_strlen(env->name) == ft_strlen(name) && ft_strncmp(env->name,
				name, ft_strlen(env->name)) == 0)
			return (1);
		env = env->next;
	}
	return (0);
}
