/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   finish.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agungor <agungor@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/01 15:32:09 by osarikay          #+#    #+#             */
/*   Updated: 2024/06/29 19:06:54 by agungor          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	null_free(void **alloced_name)
{
	if (*alloced_name)
		free(*alloced_name);
	alloced_name = NULL;
}
void	env_free(t_env *env_list)
{
	t_env	*temp;

	while (env_list)
	{
		temp = env_list;
		env_list = env_list->next;
		null_free((void **)&(temp->value));
		null_free((void **)&(temp->name));
		null_free((void **)&(temp));
	}
}

void	cmd_free(t_minishell *mini)
{
	t_cmd	*temp;

	while (mini->first_cmd)
	{
		temp = mini->first_cmd;
		mini->first_cmd = mini->first_cmd->next;
		null_free((void **)&(temp->str));
		null_free((void **)&(temp));
	}
}

void	general_free(t_minishell *mini, t_mode free_type)
{
	if (mini)
	{
		if (free_type == LINE_FREE) //! sadece o anki satır için freelenmesi gereken alanlar
		{
			if (mini->first_cmd)
			{
				cmd_free(mini);
			}
		}
		/* else if (free_type == PROGRAM_FREE)
		{
			cmd_free(mini->first_cmd); //! program kapatılması gerekiyorsa freelenmesi gereken alanlar. Biliyorum cmd_free için gereksiz gibi görülüyor fakat ileride burayı düzenleyeceğim. Şimdilik böyle kalsın. push swap için 3 lü freelemeyi hatırla :)
			null_free((void **)&mini);
		} */
		/* if (mini->env_list)
			null_free(mini->env_list); */
		//! tüm alanlara merkez struct olan --> mini üzerinden erişmemiz gerektiğini düşünüyoruz.	
	}
}
void	general_exit(t_minishell *mini, int error_num)
{
	general_free(mini, LINE_FREE);
	ft_error(error_num);
}

void	loop_free(char **str)
{
	while (*str)
	{
		free(*str);
		str++;
	}
	free(str);
}