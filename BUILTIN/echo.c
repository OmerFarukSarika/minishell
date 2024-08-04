/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osarikay <osarikay@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/02 14:56:12 by osarikay          #+#    #+#             */
/*   Updated: 2024/08/02 18:10:17 by osarikay         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int ft_echo(t_minishell *mini, t_token *token)
{
    (void)mini;
    if (ft_strncmp(token->next->str, "-n", 2) == 0)
        ft_putstr_fd(token->next->next->str, token->fd[1]);
    else
    {
        ft_putstr_fd(token->next->str, token->fd[1]);
        ft_putstr_fd("\n", token->fd[1]);
    }
    return (0);
}