/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_prepare.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agungor <agungor@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/01 20:24:50 by agungor           #+#    #+#             */
/*   Updated: 2024/08/25 21:57:13 by agungor          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../libft/libft.h"
#include "../minishell.h"
#include <stdlib.h>

static void	env_count(t_minishell *mini)
{
	t_env	*env;

	mini->env_count = 0;
	env = mini->first_env;
	while (env)
	{
		if (env->name && env->value)
			mini->env_count++;
		env = env->next;
	}
}

static void	allocate_execve_env(t_minishell *mini)
{
	char	*temp;
	int		i;
	t_env	*env;

	i = -1;
	env_count(mini);
	if (mini->env_count)
		mini->env = s_malloc(mini, mini->env_count + 1, sizeof(char **));
	env = mini->first_env;
	while (env)
	{
		if (env->name && env->value)
		{
			mini->env[++i] = my_strjoin(env->name, "=");
			if (!mini->env[i])
				general_free(mini, PROGRAM_FREE, -11, 1);
			temp = mini->env[i];
			mini->env[i] = my_strjoin(mini->env[i], env->value);
			if (!mini->env[i])
				general_free(mini, PROGRAM_FREE, -11, 1);
			free(temp);
		}
		env = env->next;
	}
}

static void	set_execve_args(t_minishell *mini)
{
	int		i;
	t_cmd	*cmd;
	t_token	*token;

	cmd = mini->first_command;
	token = mini->first_cmd;
	while (token)
	{
		i = -1;
		while (token && token->type != PIPE)
		{
			if ((token->type == CMD || token->type == BUILTIN
					|| token->type == WORD))
				cmd->str[++i] = token->str;
			token = token->next;
		}
		if (token)
			token = token->next;
		if (i != -1 && cmd)
			cmd = cmd->next;
	}
}

static void	allocate_execve_cmd(t_minishell *mini)
{
	int		argc;
	t_cmd	*cmd;
	t_token	*token;

	token = mini->first_cmd;
	cmd = mini->first_command;
	while (token)
	{
		argc = 0;
		while (token && token->type != PIPE)
		{
			if ((token->type == CMD || token->type == BUILTIN
					|| token->type == WORD))
				argc++;
			token = token->next;
		}
		if (argc)
			cmd->str = s_malloc(mini, argc + 1, sizeof(char **));
		if (argc && cmd)
			cmd = cmd->next;
		if (token)
			token = token->next;
	}
}

void	prepare_executor(t_minishell *mini)
{
	if (mini->cmd_count > 0)
	{
		allocate_execve_env(mini);
		allocate_execve_cmd(mini);
		set_execve_args(mini);
	}
	create_path_str(mini);
	check_command_with_access(mini, false);
}
