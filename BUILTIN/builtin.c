/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agungor <agungor@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/02 14:35:07 by osarikay          #+#    #+#             */
/*   Updated: 2024/08/03 15:57:02 by agungor          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
    * öncelikle builtinleri yazabilmek için çift pointer arraya cmdlerimizi atıyoruz.
    * daha sonra bu cmdlerin builtin olup olmadığını kontrol ediyoruz.
    * builtin ise ve pipe yoksa single_exec_builtin fonksiyonunu çağırıyoruz.
    * builtin ise ve pipe varsa multi_exec_builtin fonksiyonunu çağırıyoruz. Yada başka bir yöntem izlemeliyiz tek bir fonksiynon çağırarak forklu forksuz gibi bir işlem planı yapmamız gerekebilir.
    * builtin değilse return ediyoruz.
    * fork açmamız gereken yeri belirlememiz gerekiyor.
    * fork açmamız gereken yerler:
        * pipe varsa
        * builtin değilse
        * builtin ise ve pipe varsa
    * fork açmamamız gereken yerler:
    * builtin ise ve pipe yoksa
    * forkları ne zaman açıp ne zaman kapatmamız gerektiğini belirlememiz gerekiyor.
    * yani fonksiyonu çağırmanadan mı yoksa fonksiyonu çağırıp mı fork açmamız gerekiyor bunu düşünmeliyiz.
 */


#include "../minishell.h"

// int single_exec_builtin(t_minishell *mini, t_token *token)
// {
//     if (ft_strncmp(token->str, "echo", 4) == 0)
//         ft_echo(mini, token);
//     /* else if (ft_strncmp(token->str, "cd", 2) == 0)
//         ft_cd(mini, token);
//     else if (ft_strncmp(token->str, "pwd", 3) == 0)
//         ft_pwd(mini, token);
//     else if (ft_strncmp(token->str, "export", 6) == 0)
//         ft_export(mini, token);
//     else if (ft_strncmp(token->str, "unset", 5) == 0)
//         ft_unset(mini, token);
//     else if (ft_strncmp(token->str, "env", 3) == 0)
//         ft_env(mini, token);
//     else if (ft_strncmp(token->str, "exit", 4) == 0)
//         ft_exit(mini, token); */
//     return (0);
// }

/* int multi_exec_builtin(t_minishell *mini, char *str)
{
    if (ft_strncmp(str, "echo", 4) == 0)
        ft_echo(mini);
    else if (ft_strncmp(str, "cd", 2) == 0)
        ft_cd(mini);
    else if (ft_strncmp(str, "pwd", 3) == 0)
        ft_pwd(mini);
    else if (ft_strncmp(str, "export", 6) == 0)
        ft_export(mini);
    else if (ft_strncmp(str, "unset", 5) == 0)
        ft_unset(mini);
    else if (ft_strncmp(str, "env", 3) == 0)
        ft_env(mini);
    else if (ft_strncmp(str, "exit", 4) == 0)
        ft_exit(mini);
    return (0);
} */

/* int is_builtin_omerim(t_minishell *mini)
{
    if (ft_strncmp(mini->first_cmd->str, "echo", 4) == 0)
        return (1);
    else if (ft_strncmp(mini->first_cmd->str, "cd", 2) == 0)
        return (1);
    else if (ft_strncmp(mini->first_cmd->str, "pwd", 3) == 0)
        return (1);
    else if (ft_strncmp(mini->first_cmd->str, "export", 6) == 0)
        return (1);
    else if (ft_strncmp(mini->first_cmd->str, "unset", 5) == 0)
        return (1);
    else if (ft_strncmp(mini->first_cmd->str, "env", 3) == 0)
        return (1);
    else if (ft_strncmp(mini->first_cmd->str, "exit", 4) == 0)
        return (1);
    else
        return (0);
} */
/* 
void	builtin(t_minishell *mini)
{
    t_token *token;
    //int flag;

    //flag = 0;
    token = mini->first_cmd;
    while (token && token->next)
    {
        if (token->type == PIPE)
            flag = 1 ;
        if (is_builtin(mini))
        {
            //if (!flag)
                single_exec_builtin(mini, token);
             else
                multi_exec_builtin(mini, token->str);
        }
        token = token->next;   
    }
} */