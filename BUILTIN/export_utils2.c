/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_utils2.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osarikay <osarikay@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/24 21:29:13 by agungor           #+#    #+#             */
/*   Updated: 2024/08/25 18:16:06 by osarikay         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include "../libft/libft.h"

void	print_error(char *cmd)
{
	ft_putstr_fd("minishell: export: `", 2);
	ft_putstr_fd(cmd, 2);
	ft_putendl_fd("`: not a valid identifier", 2);
}

int	check_input(char *cmd, int i, bool equal_before)
{
	while (cmd[++i])
	{
		if (equal_before)
		{
			if ((ft_isalpha(cmd[i]) == 0) && cmd[i] != '_' && cmd[i] != '=')
			{
				print_error(cmd);
				return (1);
			}
			if (cmd[i] == '=')
				equal_before = false;
		}
		if (!equal_before)
		{
			if (((ft_isascii(cmd[i]) == 0) && cmd[i] != '_' && cmd[i] != '='))
			{
				print_error(cmd);
				return (1);
			}
		}
	}
	return (0);
}

int	valid_input(char *cmd)
{
	int	i;

	i = 0;
	if (cmd[0] == '_' && cmd[1] == '\0')
		return (0);
	if ((ft_isalpha(cmd[i]) == 0) && cmd[i] != '_')
	{
		ft_putstr_fd("minishell: export: `", 2);
		ft_putstr_fd(cmd, 2);
		ft_putendl_fd("`: not a valid identifier", 2);
		return (1);
	}
	if (check_input(cmd, 0, true))
		return (1);
	return (0);
}
