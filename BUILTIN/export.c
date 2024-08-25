/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agungor <agungor@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/10 17:11:14 by osarikay          #+#    #+#             */
/*   Updated: 2024/08/25 22:37:42 by agungor          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include "../libft/libft.h"
#include <stdlib.h>
#include <stdio.h>

static int	export_env_utils(t_minishell *mini, char **temp, t_token *token,
		int equal)
{
	if (temp && !is_there_env(mini, temp[0]))
	{
		if (equal == 0)
			env_add(mini, temp[0], NULL);
		else if (temp)
		{
			if (temp[1] == NULL)
				env_add(mini, temp[0], my_strdup(""));
			else
				env_add(mini, temp[0], temp[1]);
		}
		free(temp);
		return (1);
	}
	else if (temp && !is_there_env(mini, temp[0]))
	{
		env_add(mini, my_strdup(token->str), NULL);
		free(temp);
		return (1);
	}
	else
		env_change(mini, token->str);
	return (0);
}

int	export_env(t_minishell *mini, t_token *token)
{
	int		equal;
	int		valid;
	char	**temp;

	temp = NULL;
	valid = 0;
	if (token->str[0] == '=')
	{
		print_error(token->str);
		return (-127);
	}
	equal = is_any_equal(token->str);
	valid = valid_input(token->str);
	temp = ft_split(token->str, '=');
	if (valid)
	{
		free_split(temp);
		return (-127);
	}
	if (export_env_utils(mini, temp, token, equal))
		return (0);
	free_split(temp);
	return (0);
}

void	print_export(t_minishell *mini, t_env *env)
{
	t_env	*temp;

	(void)mini;
	temp = env;
	while (temp)
	{
		if (temp->value == NULL)
			printf("declare -x %s\n", temp->name);
		else
			printf("declare -x %s=\"%s\"\n", temp->name, temp->value);
		temp = temp->next;
	}
}

int	ft_export(t_minishell *mini, t_token *token)
{
	t_env	*env;
	int		result;

	result = 0;
	env = mini->first_env;
	while (token)
	{
		if (token->next && token->next->type != PIPE && export_env(mini,
				token->next))
		{
			result = -127;
		}
		else if (token->type == BUILTIN && token->next == NULL)
		{
			print_export(mini, env);
			return (result);
		}
		token = token->next;
	}
	return (result);
}
