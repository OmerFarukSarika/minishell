/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agungor <agungor@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/03 19:03:09 by agungor           #+#    #+#             */
/*   Updated: 2024/08/25 21:41:58 by agungor          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include "../libft/libft.h"
#include <unistd.h>
#include <stdlib.h>

static void	change_env_value(t_minishell *mini, char *name, char *value)
{
	t_env	*env;

	env = mini->first_env;
	while (env)
	{
		if (ft_strncmp(env->name, name, ft_strlen(env->name)) == 0)
		{
			free(env->value);
			env->value = my_strdup(value);
			return ;
		}
		env = env->next;
	}
}

int	cd_update(t_minishell *mini, char *path)
{
	char	*change;

	if (path)
	{
		if (is_there_env(mini, "OLDPWD"))
			change_env_value(mini, "OLDPWD", path);
		else
			env_add(mini, my_strdup("OLDPWD"), my_strdup(path));
	}
	change = getcwd(NULL, 0);
	if (change)
	{
		if (is_there_env(mini, "PWD"))
			change_env_value(mini, "PWD", change);
		else
			env_add(mini, my_strdup("PWD"), my_strdup(change));
		free(path);
		free(change);
		return (1);
	}
	return (0);
}

int	ft_cd(t_minishell *mini, t_token *token)
{
	char	*path;

	path = getcwd(NULL, 0);
	token = token->next;
	while (token)
	{
		if (chdir(token->str) == 0)
		{
			if (cd_update(mini, path))
				return (0);
		}
		else
		{
			ft_putstr_fd("cd: ", 2);
			ft_putstr_fd(token->str, 2);
			ft_putstr_fd(": No such file or directory\n", 2);
			free(path);
			return (-127);
		}
		token = token->next;
	}
	return (0);
}
