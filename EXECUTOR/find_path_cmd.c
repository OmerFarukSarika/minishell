/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   find_path_cmd.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agungor <agungor@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/04 18:35:33 by agungor           #+#    #+#             */
/*   Updated: 2024/08/05 19:23:17 by agungor          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

/* static void	create_path_str(t_minishell *mini)
{
	t_env	*env;

	env = mini->first_env;
	while (env)
	{
		if (!ft_strncmp(env->name, "PATH", 4))
		{
			mini->path_str = ft_split(env->value, ':');
			return ;
		}
		env = env->next;
	}
}

static char *create_cmd_path(char *cmd, char *path)
{
	char	*result;
	char	*temp;
	
	result = ft_strjoin(cmd, "/");
	temp = result;
	result = ft_strjoin(path, cmd);
	null_free((void *)& temp);
	return (result);
}

void	check_command_with_access(t_minishell *mini)
{
	t_cmd	*cmd;

	create_path_str(mini);			//! path oluşturuldu.			line düzeyinde freelenmesi gerekmektedir.
	cmd = mini->first_command;
	while (cmd)
	{
		while ()
		create_cmd_path(cmd->token->str,);
	}
} */