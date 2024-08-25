/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osarikay <osarikay@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/01 15:32:16 by osarikay          #+#    #+#             */
/*   Updated: 2024/08/25 18:18:15 by osarikay         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../libft/libft.h"
#include "../minishell.h"
#include <stdio.h>

int	is_token(char *str, int i)
{
	if (str[i] == '|' || str[i] == '<' || str[i] == '>')
		return (1);
	return (0);
}

int	ft_error(int error_num)
{
	if (!error_num)
		return (0);
	else if (error_num == -1)
		ft_putstr_fd("Error: wrong number of arguments\n", 2);
	else if (error_num == -2)
		ft_putstr_fd("Error: quote error\n", 2);
	else if (error_num == -3)
		ft_putstr_fd("bash: syntax error near unexpected token `<'\n", 2);
	else if (error_num == -4)
		ft_putstr_fd("bash: syntax error near unexpected token `<<'\n", 2);
	else if (error_num == -5)
		ft_putstr_fd("bash: syntax error near unexpected token `|'\n", 2);
	else if (error_num == -6)
		ft_putstr_fd("bash: syntax error near unexpected token `>'\n", 2);
	else if (error_num == -7)
		ft_putstr_fd("bash: syntax error near unexpected token `>>'\n", 2);
	else if (error_num == -8)
		ft_putstr_fd("bash: syntax error near unexpected token `newline'\n", 2);
	else if (error_num == -11)
		ft_putstr_fd("Error: malloc failed\n", 2);
	else if (error_num == -13)
		perror("execve error");
	return (error_num);
}
