/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   analyze_code_type.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osarikay <osarikay@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/03 15:29:03 by agungor           #+#    #+#             */
/*   Updated: 2024/08/25 18:21:34 by osarikay         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include "../libft/libft.h"

static void	is_builtin(t_token *token)
{
	if (!ft_strncmp(token->str, "echo", ft_strlen(token->str))
		|| !ft_strncmp(token->str, "cd", ft_strlen(token->str))
		|| !ft_strncmp(token->str, "pwd", ft_strlen(token->str))
		|| !ft_strncmp(token->str, "export", ft_strlen(token->str))
		|| !ft_strncmp(token->str, "unset", ft_strlen(token->str))
		|| !ft_strncmp(token->str, "env", ft_strlen(token->str))
		|| !ft_strncmp(token->str, "exit", ft_strlen(token->str)))
		token->type = BUILTIN;
}

void	analyze_code_type(t_minishell *mini)
{
	t_token	*token;

	mini->cmd_count = 0;
	mini->builtin_count = 0;
	token = mini->first_cmd;
	while (token)
	{
		if (token->type == CMD)
		{
			is_builtin(token);
			if (token->type == BUILTIN)
				mini->builtin_count++;
			else
				mini->cmd_count++;
		}
		token = token->next;
	}
}
