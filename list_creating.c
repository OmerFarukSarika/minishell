/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   list_creating.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agungor <agungor@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/20 20:03:56 by agungor           #+#    #+#             */
/*   Updated: 2024/07/02 18:18:45 by agungor          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	string_selection(t_minishell *mini, t_cmd *new)
{
	int	i;
	int	j;

	j = -1;
	i = mini->start - 1;
	new->str = s_malloc(mini, mini->end - mini->start + 2, sizeof(char));
	while (++i <= mini->end)
		new->str[++j] = mini->line[i];
	new->str[++j] = '\0';
}
/*
! printf(" start = %d\n end = %d\n", mini->start, mini->end);
 
*/


void	cmd_add(t_minishell *mini, t_token status, t_token type)
{
	t_cmd	*new;

	printf("cmd addtek ----> start = %d   end = %d\n", mini->start, mini->end);
	new = s_malloc(mini, 1, sizeof(t_cmd));
	string_selection(mini, new);
	new->status = status;
	new->type = type;
	new->next = NULL;
	if (!mini->first_cmd)
		mini->first_cmd = new;
	else
		mini->last_cmd->next = new;		//! listeyi bağlamak için
		//mini->last_cmd = new;       	//! listenin son elemanını göstermek için
	mini->last_cmd = new;				//! her case içerisinde yapıldığı için buraya taşıdım.
	mini->start = mini->end + 1;
}

void	env_add(t_minishell *mini, char *name, char *value)
{
	t_env	*new;

	new = s_malloc(NULL, 1, sizeof(t_env));
	new->name = name;
	new->value = value;
	new->next = NULL; //* calloc üzerince açtığımız için define'ı NULL olarak gelmektedir.
	if (!mini->first_env)
		mini->first_env = new;
	else
		mini->last_env->next = new;
	mini->last_env = new; //! her case içerisinde yapıldığı için buraya taşıdım.
}
/*
	line = ome"r"|arif

	cmd = ome
	cmd = r	status D_QUOTE
	cmd = |
	cmd = arif */