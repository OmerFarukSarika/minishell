/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osarikay <osarikay@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/01 16:44:14 by osarikay          #+#    #+#             */
/*   Updated: 2024/07/15 15:51:52 by osarikay         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	env_free(t_env *env_list)
{
	t_env	*temp;

	while (env_list)
	{
		temp = env_list;
		env_list = env_list->next;
		null_free((void *)&(temp->name));
		null_free((void *)&(temp->value));
		null_free((void *)&(temp));
	}
}

void	env_list(char **env, t_minishell *mini)
{
	int		i;
	char	**list;

	i = -1;
	while (env && env[++i])
	{
		list = ft_split(env[i], '=');
		if (list)
		{
			env_add(mini, list[0], list[1]);
			free(list);
		}
		else
			general_free(mini, PROGRAM_FREE, -11);
	}
}
