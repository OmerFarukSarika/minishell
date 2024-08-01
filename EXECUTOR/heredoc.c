/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osarikay <osarikay@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/01 17:35:19 by osarikay          #+#    #+#             */
/*   Updated: 2024/08/01 17:36:29 by osarikay         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static int	check_end_of_file(char *res, char *eof, char *last_line)
{
	int len1;
	int len2;

	len1 = ft_strlen(eof);
	len2 = ft_strlen(last_line); 
	if (len1 == len2)
		if (!(ft_strncmp(last_line, eof, len1)))
		{
			ft_putstr_fd(res, 1);
			return (-1);
		}
	return (0);
}

void    exec_heredoc(t_minishell *mini)
{
    t_token	*token;
	char	*temp_str;
	char	*result_str;

	temp_str = NULL;
	result_str = ft_strdup("");
	token = mini->first_cmd;
	while (token)
	{
		if (token->next && token->type == D_LESS)
		{
			while (1)
			{
				mini->heredoc_str = readline("> ");
				if (ft_strncmp(mini->heredoc_str, token->next->str, ft_strlen(token->next->str)))
				{
					result_str = ft_strjoin(result_str, mini->heredoc_str);
					result_str = ft_strjoin(result_str, "\n");
				}
				null_free((void *)&temp_str);
				if (check_end_of_file(result_str, token->next->str, mini->heredoc_str))
				{
					null_free((void *)&result_str);
					break ;
				}
				null_free((void *)&mini->heredoc_str);
			}
		}
		token = token->next;
	}
	
}