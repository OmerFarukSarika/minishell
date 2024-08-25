/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agungor <agungor@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/02 14:56:12 by osarikay          #+#    #+#             */
/*   Updated: 2024/08/25 22:38:17 by agungor          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include "../libft/libft.h"

static int	is_a_option(t_token *token)
{
	int	i;

	i = 0;
	if (token->next && token->str[i] == '\0')
		token = token->next;
	if (token && token->str[i] != '-')
		return (0);
	i++;
	while (token && token->str[i] == 'n')
	{
		i++;
		if (token->str[i] == '-')
			return (0);
		if (token->str[i] == '\0')
			return (1);
	}
	return (0);
}

static t_token	*skip_option(t_token *token)
{
	int	i;

	while (token)
	{
		i = -1;
		while (token->str[++i])
		{
			if (token->str[0] != '-')
				return (token);
			if (token->str[i] == '-' && token->str[i + 1] == 'n')
				i++;
			if (token->str[i] == '-' && token->str[i + 1] == '-')
				return (token);
			if (token->str[i] && token->str[i] != 'n')
				return (token);
		}
		token = token->next;
	}
	return (token);
}

static void	echo_utils(t_token *token, int option, int fd)
{
	while (token && token->type != PIPE)
	{
		if (token->str[0] && token->type == WORD)
			ft_putstr_fd(token->str, fd);
		if (!option && !token->next)
			ft_putchar_fd('\n', fd);
		if (token->next)
		{
			if (token->str[0] && (token->type == WORD || token->prev->type)
				&& token->next->type == WORD)
				ft_putchar_fd(' ', fd);
			token = token->next;
		}
		else
			break ;
	}
}

int	ft_echo(t_minishell *mini, t_token *token)
{
	int	option;
	int	fd;

	(void)mini;
	fd = token->fd[1];
	if (token->next)
		token = token->next;
	else
	{
		ft_putchar_fd('\n', fd);
		return (0);
	}
	option = is_a_option(token);
	if (option)
		token = skip_option(token);
	echo_utils(token, option, fd);
	return (0);
}
