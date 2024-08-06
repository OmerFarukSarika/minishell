/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   analyze_code_type.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osarikay <osarikay@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/03 15:29:03 by agungor           #+#    #+#             */
/*   Updated: 2024/08/06 15:24:04 by osarikay         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"


//*		echo1 gibi bir ifadenin builtin olarak alınmaması için dışarıdan girilen input boyutunda bakmak daha güvenli olmaktadır.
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

	mini->cmd_count = 0;							//* her line içinde tekrardan 0 olarak başlatılmalıdır.
	mini->builtin_count = 0;						//* her line içinde tekrardan 0 olarak başlatılmalıdır.
	token = mini->first_cmd;
	while(token)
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
	// printf("cmd_count     = %d\n", mini->cmd_count);
	// printf("builtin_count = %d\n", mini->builtin_count);
}

//* sadece builtinse main process
//* command sayısı 1 den fazla ise fork aracılığı çalışmalı.
//*		