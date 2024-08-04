/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agungor <agungor@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/01 17:35:19 by osarikay          #+#    #+#             */
/*   Updated: 2024/08/03 15:26:10 by agungor          ###   ########.fr       */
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
			//! alttaki satır kontrol amaçlıdır...
			ft_putstr_fd(res, 1);
			return (-1);
		}
	return (0);
}


static void	heredoc_join(t_minishell *mini, t_token *token)
{
	char	*temp_str;
	char	*result_str;

	temp_str = NULL;
	if (token->next && token->type == D_LESS)
	{
		result_str = ft_strdup("");
		while (1)
		{
			mini->heredoc_str = readline("> ");
			if (check_end_of_file(result_str, token->next->str, mini->heredoc_str))
			{
				null_free((void *)&result_str);
				break ;
			}
			temp_str = result_str;
			result_str = ft_strjoin(result_str, mini->heredoc_str);
			null_free((void *)&temp_str);
			temp_str = result_str;
			result_str = ft_strjoin(result_str, "\n");
			null_free((void *)&temp_str);
			null_free((void *)&mini->heredoc_str);
		}
		null_free((void *)&mini->heredoc_str);
	}
}

void    manage_heredoc_input(t_minishell *mini)
{
    t_token	*token;

	token = mini->first_cmd;
	while (token)
	{
		heredoc_join(mini, token);
		token = token->next;
	}

}
