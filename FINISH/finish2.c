/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   finish2.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agungor <agungor@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/30 14:01:36 by agungor           #+#    #+#             */
/*   Updated: 2024/08/05 19:23:42 by agungor          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

//* command ve pipe için aynı free fonksiyonu çağrılmalı

void	pipe_free(t_minishell *mini)
{
	t_pipe	*temp;
	
	while(mini->first_pipe)
	{
		temp = mini->first_pipe;
		mini->first_pipe = mini->first_pipe->next;
		null_free((void *)&temp);
	}
}

void	command_free(t_minishell *mini)
{
	t_cmd	*temp;

	while(mini->first_command)
	{
		temp = mini->first_command;
		mini->first_command = mini->first_command->next;
		null_free((void *)&temp);
	}
}

/* void	execve_str_free(t_minishell	*mini)
{
	int	i;
	int	j;

	i = -1;
	while(mini->execve_str[++i])
	{
		j = -1;
		while(mini->execve_str[i][++j])
			;
		free(mini->execve_str[i][j]);
		free(mini->execve_str[i]);
	}
	free(mini->execve_str);
} */