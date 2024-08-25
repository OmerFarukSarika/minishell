/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osarikay <osarikay@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/02 14:35:07 by osarikay          #+#    #+#             */
/*   Updated: 2024/08/25 18:12:51 by osarikay         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include "../libft/libft.h"

int	single_exec_builtin(t_minishell *mini, t_token *token)
{
	if (ft_strncmp(token->str, "echo", 4) == 0)
		(*get_mini())->exit_status = ft_echo(mini, token);
	else if (ft_strncmp(token->str, "pwd", 3) == 0)
		(*get_mini())->exit_status = ft_pwd(token);
	else if (ft_strncmp(token->str, "env", 3) == 0)
		(*get_mini())->exit_status = ft_env(mini);
	else if (ft_strncmp(token->str, "cd", 2) == 0)
		(*get_mini())->exit_status = ft_cd(mini, token);
	else if (ft_strncmp(token->str, "export", 6) == 0)
		(*get_mini())->exit_status = ft_export(mini, token);
	else if (ft_strncmp(token->str, "unset", 5) == 0)
		(*get_mini())->exit_status = ft_unset(mini, token);
	else if (ft_strncmp(token->str, "exit", 4) == 0)
		ft_exit(mini, token);
	return (0);
}
