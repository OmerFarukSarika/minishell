/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osarikay <osarikay@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/06 19:37:30 by osarikay          #+#    #+#             */
/*   Updated: 2024/08/06 19:38:17 by osarikay         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int ft_env(t_minishell *mini)
{
    t_env *env;

    env = mini->first_env;
    while (env)
    {
        if (env->value)
        {
            ft_putstr_fd(env->name, 1);
            ft_putstr_fd("=", 1);
            ft_putendl_fd(env->value, 1);
        }
        env = env->next;
    }
    return (0);
}