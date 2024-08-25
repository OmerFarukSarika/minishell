/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osarikay <osarikay@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/01 17:35:19 by osarikay          #+#    #+#             */
/*   Updated: 2024/08/25 18:21:26 by osarikay         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include "../libft/libft.h"
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <readline/readline.h>
#include <readline/history.h>

static int	check_end_of_file(char *eof, char *last_line)
{
	int	len1;
	int	len2;

	len1 = ft_strlen(eof);
	len2 = ft_strlen(last_line);
	if (len1 == len2)
	{
		if (!(ft_strncmp(last_line, eof, len1)))
			return (-1);
	}
	return (0);
}

static void	heredoc_join(t_minishell *mini, t_token *token)
{
	while (1)
	{
		mini->heredoc_str = readline("> ");
		if (!mini->heredoc_str || check_end_of_file(token->next->str,
				mini->heredoc_str))
		{
			null_free((void *)&mini->heredoc_str);
			break ;
		}
		ft_putstr_fd(mini->heredoc_str, token->fd[1]);
		ft_putstr_fd("\n", token->fd[1]);
		null_free((void *)&mini->heredoc_str);
	}
	null_free((void *)&mini->heredoc_str);
}

static void	creat_fork_heredoc(t_minishell *mini, t_token *token)
{
	pid_t	pid;

	pid = fork();
	if (pid < 0)
	{
		perror("fork");
		general_free(mini, PROGRAM_FREE, -12, 1);
	}
	else if (pid == 0)
	{
		(*get_mini())->shell_status = 1;
		heredoc_join(mini, token);
		exit(0);
	}
	else
	{
		mini->shell_status = 5;
		waitpid(pid, NULL, 0);
	}
}

void	manage_heredoc_input(t_minishell *mini)
{
	t_token	*token;

	token = mini->first_cmd;
	while (token)
	{
		if (token->next && token->type == D_LESS)
			creat_fork_heredoc(mini, token);
		if (mini->handle_heredoc)
			break ;
		token = token->next;
	}
}
