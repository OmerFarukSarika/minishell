/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osarikay <osarikay@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/06 19:33:47 by osarikay          #+#    #+#             */
/*   Updated: 2024/08/06 19:35:32 by osarikay         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int ft_pwd(t_minishell *mini)
{
    (void)mini;
    char *pwd;

    pwd = getcwd(NULL, 0);
    if (!pwd)
    {
        perror("pwd");
        return (1);
    }
    ft_putendl_fd(pwd, 1);
    free(pwd);
    return (0);
}