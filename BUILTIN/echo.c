/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osarikay <osarikay@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/02 14:56:12 by osarikay          #+#    #+#             */
/*   Updated: 2024/08/06 20:40:28 by osarikay         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static int  is_a_option(t_token *token)
{
    int i;

    i = 0;
    if (token->str[i] != '-')
        return (0);
    i++;
    while (token->str[i] == 'n')
    {
        i++;
        if (token->str[i] == '\0')
            return (1);
    }
    return (0);
}

static t_token *skip_option(t_token *token)
{
    int i;

    i = 0;
    while (token)
    {
        if (token->str[i] == '-')
        {
            i++;
            while (token->str[i] == 'n')
            {
                i++;
                if (token->str[i] != 'n')
                    return (token);
                if (token->str[i] == '\0')
                    token = token->next;
            }
        }
        token = token->next;
    }
    return (token);
}

int ft_echo(t_minishell *mini, t_token *token)
{
    (void)mini;
    int option;
    int fd;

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
    while (token)
    {
        ft_putstr_fd(token->str, fd);
        if (!option && !token->next)
            ft_putchar_fd('\n', fd);
        if (token->next)
        {
            ft_putchar_fd(' ', fd);
            token = token->next;    
        }
        else
            break;
    }
    return (0);
}
