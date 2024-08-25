/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osarikay <osarikay@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/06 20:36:16 by osarikay          #+#    #+#             */
/*   Updated: 2024/08/25 18:13:46 by osarikay         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include "../libft/libft.h"
#include <stdlib.h>

int	args_is_number(char *str)
{
	int	i;

	i = 0;
	str = ft_strtrim(str, " ");
	while (str[i])
	{
		if (!ft_isdigit(str[i]))
		{
			free(str);
			return (0);
		}
		i++;
	}
	free(str);
	return (1);
}

int	is_any_args(t_token *token)
{
	t_token	*temp;

	temp = token;
	if (temp->next)
		return (1);
	return (0);
}

static int	exit_utils(t_minishell *mini, t_token *temp, int temp_exit)
{
	if (temp && temp->next && args_is_number(temp->next->str))
	{
		if (temp->next->next)
		{
			ft_putstr_fd("exit\nexit: too many arguments\n", 1);
			mini->exit_status = -127;
			return (1);
		}
		temp_exit = ft_atoi(temp->next->str);
		general_free(mini, LINE_FREE, 0, temp_exit);
		general_free(mini, PROGRAM_FREE, 0, temp_exit);
	}
	else
	{
		ft_putstr_fd("exit\nexit: ", 1);
		ft_putstr_fd(temp->next->str, 1);
		ft_putstr_fd(": numeric argument required\n", 1);
		general_free(mini, LINE_FREE, 0, 0);
		general_free(mini, PROGRAM_FREE, 0, 255);
	}
	return (0);
}

void	ft_exit(t_minishell *mini, t_token *token)
{
	t_token	*temp;
	int		temp_exit;

	temp_exit = 0;
	temp = token;
	if (temp && !is_any_args(temp))
	{
		temp_exit = mini->exit_status;
		ft_putstr_fd("exit\n", temp->fd[0]);
		general_free(mini, LINE_FREE, 0, 0);
		general_free(mini, PROGRAM_FREE, 0, temp_exit);
		exit(temp_exit);
	}
	else if (exit_utils(mini, temp, temp_exit))
		return ;
}
