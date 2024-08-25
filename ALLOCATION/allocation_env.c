/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   allocation_env.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agungor <agungor@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/01 16:44:14 by osarikay          #+#    #+#             */
/*   Updated: 2024/08/25 21:41:58 by agungor          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include "../libft/libft.h"
#include <stdlib.h>
#include <unistd.h>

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
	char	*path_value;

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
			general_free(mini, PROGRAM_FREE, -11, 1);
	}
	if (!mini->first_env)
	{
		path_value = getcwd(NULL, 0);
		env_add(mini, my_strdup("SHLVL"), my_strdup("1"));
		env_add(mini, my_strdup("PWD"), path_value);
	}
}
