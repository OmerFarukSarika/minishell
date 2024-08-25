/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   find_path_cmd.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agungor <agungor@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/04 18:35:33 by agungor           #+#    #+#             */
/*   Updated: 2024/08/25 21:46:32 by agungor          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include "../libft/libft.h"
#include <unistd.h>

void	create_path_str(t_minishell *mini)
{
	t_env	*env;
	int		i;

	i = 0;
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

static char	*create_cmd_path(char *cmd, char *path)
{
	char	*result;
	char	*temp;

	result = my_strjoin("/", cmd);
	temp = result;
	result = my_strjoin(path, result);
	null_free((void *)&temp);
	return (result);
}

static void	find_cmd_with_access(t_minishell *mini, t_cmd *cmd, bool *status)
{
	int	i;

	i = -1;
	while (mini->path_str && cmd->token->type == CMD && mini->path_str[++i])
	{
		if (!ft_strnstr(cmd->token->str, "/", ft_strlen(cmd->token->str)))
			cmd->path = create_cmd_path(cmd->token->str, mini->path_str[i]);
		else
			cmd->path = my_strdup(cmd->token->str);
		if (!access(cmd->path, F_OK))
		{
			cmd->status = CMD_FOUND;
			*status = true;
			break ;
		}
		null_free((void *)&cmd->path);
	}
}

void	check_command_with_access(t_minishell *mini, bool status)
{
	t_cmd	*cmd;

	cmd = mini->first_command;
	while (cmd)
	{
		status = false;
		find_cmd_with_access(mini, cmd, &status);
		if (!status && (cmd->token->type == CMD))
		{
			cmd->status = CMD_NOT_FOUND;
			mini->exit_status = 127;
			ft_putstr_fd("bash: ", 2);
			ft_putstr_fd(cmd->token->str, 2);
			ft_putendl_fd(": command not found", 2);
		}
		cmd = cmd->next;
	}
}
