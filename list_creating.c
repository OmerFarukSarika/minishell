/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   list_creating.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agungor <agungor@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/20 20:03:56 by agungor           #+#    #+#             */
/*   Updated: 2024/07/29 15:12:20 by agungor          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	string_selection(t_minishell *mini, t_token *new)
{
	int	i;
	int	j;

	j = -1;
	i = mini->start - 1;
	new->str = s_malloc(mini, mini->end - mini->start + 2, sizeof(char));
	while (++i <= mini->end)
		new->str[++j] = mini->line[i];
	new->str[++j] = '\0';
}

void	cmd_add(t_minishell *mini, t_status status, t_token_type type)
{
	t_token	*new;

	new = s_malloc(mini, 1, sizeof(t_token));
	string_selection(mini, new);
	new->status = status;
	new->type = type;
	new->next = NULL;
	if (!mini->first_cmd)
	{
		mini->first_cmd = new;
		mini->first_cmd->prev = NULL;	//!	zaten calloc ile açıldı NULL
	}
	else
	{
		mini->last_cmd->next = new;
		new->prev = mini->last_cmd;
	}
	mini->last_cmd = new;
	mini->start = mini->end + 1;
}

void	env_add(t_minishell *mini, char *name, char *value)
{
	t_env	*new;

	new = s_malloc(mini, 1, sizeof(t_env));
	new->name = name;
	new->value = value;
	new->next = NULL;
	if (!mini->first_env)
		mini->first_env = new;
	else
		mini->last_env->next = new;
	mini->last_env = new;
}

void	line_add(t_minishell *mini)
{
	t_line	*new;

	new = s_malloc(mini, 1, sizeof(t_line));
	new->line = mini->line;
	if (!mini->first_line)
		mini->first_line = new;
	else
		mini->last_line->next = new;
	mini->last_line = new;
}
