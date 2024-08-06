/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osarikay <osarikay@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/03 19:03:09 by agungor           #+#    #+#             */
/*   Updated: 2024/08/06 20:34:45 by osarikay         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static void change_env_value(t_minishell *mini, char *name, char *value)
{
    t_env *env;

    env = mini->first_env;
    while (env)
    {
        if (ft_strncmp(env->name, name, ft_strlen(env->name)) == 0)
        {
            free(env->value);
            env->value = ft_strdup(value);
            return ;
        }
        env = env->next;
    }
}

int ft_cd(t_minishell *mini, t_token *token)
{
    (void)mini;
    char *path;
    char *change;

    path = getcwd(NULL, 0);
    token = token->next;
    while (token)
    {
        if (chdir(token->str) == 0)
        {
            change_env_value(mini, "OLDPWD", path);
            change = getcwd(NULL, 0);
            change_env_value(mini, "PWD", change);
            free(path);
            free(change);
            return (0);
        }
        token = token->next;
    }
    return (0);
}
